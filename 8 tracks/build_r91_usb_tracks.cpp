// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R91, the pack 8 tracks (version 28): tracks 5 to 8 over USB, in place of tracks 1 to 4 or beside them in mono.
//
// The unit's own setting USB MODE says what a computer gets: 2CH the stereo mix, 8CH tracks 1 to 4 as four stereo pairs,
// 10CH the mix and then the four pairs. The pack's option `usb tracks` says what fills those pairs:
//   1-4     tracks 1 to 4, as the unit does by itself;
//   5-8     tracks 5 to 8, in stereo;
//   8 mono  all eight, a channel each: track 1 on the first pair's left, track 2 on its right, and so on to track 8 on
//           the last pair's right. A channel is half the sum of its track's two sides.
// The computer sees the same device with the same channels each time, whose names still say Track 1 to Track 4.
//
// What the computer gets of tracks 5 to 8 is what it gets of tracks 1 to 4 on 1-4:
//   - each track as it goes into the mix: after its level, pan, mute, solo, the gains and the stages other packs joined
//     (op1f_ext_share, 8 tracks/build_b_play.cpp);
//   - through the tape's own fade as it starts and stops, and the tape's gentle filter, as the mix has them;
//   - what is played live, or comes in, on the selected track's channels: on 5-8, with one of tracks 1 to 4 selected, on
//     none.
//
// Where it is done. The firmware keeps one buffer of a block for each of its four tracks, 64 samples left and then 64
// right, and sends them. Other packs read those buffers, or write them, at the entry of the firmware's tape mixer; so
// they stand untouched until that mixer has returned, and only then they are written here. The live sound is added after
// that, once in every block (op1f_track_output, 8 tracks/build_b_record.cpp, asks op1f_usb_live). Nothing but USB is
// changed by this: the mix is made before.
//
// Two things the firmware leaves out for its fourth buffer in 8CH, and which are done here for what stands in it: the
// filter and the fade (track 4 on 8 mono), and the silence while the tape stands still, without which the last block
// would be sent over and over.
//
// On 1-4, and in 2CH, op1f_usb_tracks_block answers 0 at once and nothing is different from version 27.
//
// Threads: op1f_usb_tracks_block and op1f_usb_live on the audio thread (no log there), op1f_usb_tracks_frame on the
// display thread. One byte goes between them, op1f_usb_choice.
//
// Freestanding: nothing is divided at run time, nothing of a runtime is called. Compiled for the PC with OP1F_HOST by a
// harness (for tests this tree does not hold) that defines the stand-ins named below before it takes this file in.

#include "build_r6e_card.h"

typedef unsigned int u32;
typedef int i32;

#ifndef OP1F_HOST
typedef void (*MixerFn)(int speed, void* state);
typedef i32* (*TrackOutputFn)(int track);
#define STOCK_MIXER ((MixerFn)0x8f01f4e0u)
#define STOCK_TRACK_OUTPUT ((TrackOutputFn)0x8f01e3ecu)     // the buffer of track 0 to 3 for this block, in the USB mode as it is
#define USB_MODE (*(volatile u32*)0x848ce514u)              // the setting USB MODE: 0 2CH, 1 8CH, 2 10CH
#define TAPE_LEVEL (*(volatile i32*)0x84c62310u)            // the fade at crawling speeds, Q31, where the last block left it
#define TAPE_HELD (*(volatile i32*)0x08026d40u)             // 99: the mixer takes the speed as 0 for its filter
#define TAPE_FILTERS ((const i32*)0x119047f4u)              // the filter's factor by speed, Q31, FILTER_LAST for up to twice the tape's speed
#define LIVE_LEFT ((const i32*)0x11902ba0u)                 // the live sound of this block, 64 samples a side
#define LIVE_RIGHT ((const i32*)0x11902ca0u)
static inline i32 mult_t(i32 a, i32 b) {                    // R = Ra * Rb (T): fraction multiply, truncated
    i32 r;
    asm("%0 = %1 * %2 (T);" : "=d"(r) : "d"(a), "d"(b));
    return r;
}
static inline i32 add_s(i32 a, i32 b) {                     // R = Ra + Rb (S): saturating add
    i32 r;
    asm("%0 = %1 + %2 (S);" : "=d"(r) : "d"(a), "d"(b));
    return r;
}
#endif

enum { TRACKS = 4, SAMPLES = 64, FILTER_LAST = 128, FILTER_TOP = 160, HELD = 99, QUIET = 16, LOG_BUDGET = 16 };
enum { OPTION_USB_TRACKS = 0, ONE_TO_FOUR = 0, FIVE_TO_EIGHT = 1, EIGHT_MONO = 2 };             // the option and its choices
enum { MODE_2CH = 0, MODE_8CH = 1 };

extern "C" const Op1fCard op1f_card_8_tracks OP1F_NAMED("op1f_card_8_tracks");
extern "C" i32 op1f_ext_share[TRACKS][2 * SAMPLES] OP1F_NAMED("op1f_ext_share");              // build_b_play.cpp: this block's tracks 5 to 8
extern "C" volatile u32 op1f_ext_share_at[TRACKS] OP1F_NAMED("op1f_ext_share_at");            // the block each was last written in
extern "C" volatile u32 op1f_ext_share_blocks OP1F_NAMED("op1f_ext_share_blocks");            // counts the blocks the tape was mixed in

extern "C" volatile unsigned char op1f_usb_choice OP1F_NAMED("op1f_usb_choice");              // the option as last read
volatile unsigned char op1f_usb_choice;

static i32 filter_was[TRACKS][2], filter_fourth;            // the filter's last sample: tracks 5 to 8, left (or mono) and right; track 4 in mono
static unsigned char filter_for;                            // the choice those are of
static i32 fade[SAMPLES];
static u32 live_block;                                      // op1f_ext_share_blocks as op1f_usb_live last found it
static u32 log_budget = LOG_BUDGET;
static const char LOG_FILE[] = "../src/main/op1f_usb_tracks.cpp";

// One channel through the tape's filter and fade; `out` may be `in`. Without sound in this block the filter runs out,
// and then the channel is silent, exactly.
static void tape_channel(i32* out, const i32* in, int sounds, i32 factor, i32* was) {
    i32 y = *was;
    if (!sounds && y < (i32)QUIET && y > -(i32)QUIET) {
        *was = 0;
        for (u32 i = 0; i < SAMPLES; ++i) out[i] = 0;
        return;
    }
    for (u32 i = 0; i < SAMPLES; ++i) {
        y -= mult_t(factor, y);
        if (sounds) y = add_s(y, mult_t(factor, in[i]));
        out[i] = mult_t(y, fade[i]);
    }
    *was = y;
}

// The end of op1f_mixer_ext (8 tracks/build_b_play.cpp): `block` is the number of this block (op1f_ext_share_blocks). 0: not
// chosen, nothing done, the caller calls the firmware's mixer. 1: the mixer was called here, and the four buffers hold
// what is chosen.
extern "C" int op1f_usb_tracks_block(int speed, void* state, u32 block) OP1F_NAMED("op1f_usb_tracks_block");
extern "C" int op1f_usb_tracks_block(int speed, void* state, u32 block) {
    const unsigned char choice = op1f_usb_choice;
    const u32 mode = USB_MODE;
    if (choice == ONE_TO_FOUR || mode == MODE_2CH) {
        filter_for = ONE_TO_FOUR;
        return 0;
    }
    if (filter_for != choice) {
        filter_for = choice;
        for (u32 t = 0; t < TRACKS; ++t) filter_was[t][0] = filter_was[t][1] = 0;
        filter_fourth = 0;
    }
    const volatile i32* start = (const volatile i32*)state; // the start's and stop's fade: where it is, its step a sample
    i32 value = start[0];
    const i32 value_step = start[1];
    i32 level = TAPE_LEVEL;
    STOCK_MIXER(speed, state);
    const i32 level_step = (TAPE_LEVEL - level) >> 6;       // the mixer ramped it over the block
    for (u32 i = 0; i < SAMPLES; ++i) {
        value = add_s(value, value_step);
        fade[i] = mult_t(level, value);
        level += level_step;
    }
    u32 fast = TAPE_HELD == HELD ? 0u : (u32)(speed < 0 ? -(u32)speed : (u32)speed) >> 23;
    u32 place = fast >= (u32)FILTER_TOP ? 0u : (u32)FILTER_TOP - fast;
    if (place > (u32)FILTER_LAST) place = FILTER_LAST;
    const i32 factor = TAPE_FILTERS[place];

    i32* out[TRACKS];
    for (u32 t = 0; t < TRACKS; ++t) out[t] = STOCK_TRACK_OUTPUT((int)t);
    if (choice != EIGHT_MONO) {
        for (u32 t = 0; t < TRACKS; ++t)
            for (u32 side = 0; side < 2; ++side)            // a share of an older block is silence
                tape_channel(out[t] + side * SAMPLES, op1f_ext_share[t] + side * SAMPLES, op1f_ext_share_at[t] == block, factor, &filter_was[t][side]);
        return 1;
    }
    for (u32 pair = 0; pair < 2; ++pair) {                  // tracks 1 to 4 first: the pair written is one already read
        const i32* one = out[2 * pair];
        const i32* two = out[2 * pair + 1];
        i32* to = out[pair];
        for (u32 i = 0; i < SAMPLES; ++i) {
            const i32 left = (one[i] >> 1) + (one[i + SAMPLES] >> 1), right = (two[i] >> 1) + (two[i + SAMPLES] >> 1);
            to[i] = left;
            to[i + SAMPLES] = right;
        }
    }
    if (mode == MODE_8CH) tape_channel(out[1] + SAMPLES, out[1] + SAMPLES, 1, factor, &filter_fourth);
    for (u32 t = 0; t < TRACKS; ++t) {
        i32* to = out[2 + (t >> 1)] + (t & 1) * SAMPLES;
        const i32* in = op1f_ext_share[t];
        const int sounds = op1f_ext_share_at[t] == block;
        if (sounds)
            for (u32 i = 0; i < SAMPLES; ++i) to[i] = (in[i] >> 1) + (in[i + SAMPLES] >> 1);
        tape_channel(to, to, sounds, factor, &filter_was[t][0]);
    }
    return 1;
}

// Once in every block, after the tape: the firmware is about to add the live sound to the buffer of the selected track
// `track` (0 to 7). Answers the track whose buffer it is to take, 4 and up for none (8 tracks/build_b_record.cpp). On 5-8 the
// two fours change places, since the firmware's four buffers are tracks 5 to 8's then. On 8 mono the sound is added here,
// to the track's one channel. In a block the tape was not mixed in, the four buffers are silenced first.
extern "C" int op1f_usb_live(int track) OP1F_NAMED("op1f_usb_live");
extern "C" int op1f_usb_live(int track) {
    const u32 blocks = op1f_ext_share_blocks;
    const int stands = blocks == live_block;
    live_block = blocks;
    const unsigned char choice = op1f_usb_choice;
    if (choice == ONE_TO_FOUR || USB_MODE == MODE_2CH) return track;
    if (stands)
        for (u32 t = 0; t < TRACKS; ++t) {
            i32* out = STOCK_TRACK_OUTPUT((int)t);
            for (u32 i = 0; i < 2 * SAMPLES; ++i) out[i] = 0;
        }
    if ((u32)track >= 2u * TRACKS) return track;
    if (choice != EIGHT_MONO) return track ^ TRACKS;
    i32* to = STOCK_TRACK_OUTPUT(track >> 1) + (track & 1) * SAMPLES;
    const i32* left = LIVE_LEFT;
    const i32* right = LIVE_RIGHT;
    for (u32 i = 0; i < SAMPLES; ++i) to[i] = add_s(to[i], (left[i] >> 1) + (right[i] >> 1));
    return TRACKS;
}

// Once a frame, inside the pack's frame function (eight_tracks_frame): the option as it stands. The option is asked for as
// an optional name, through a pointer the compiler cannot see through; a base without options is 1-4.
extern "C" volatile u32 op1f_eight_tracks asm("op1f_eight_tracks");        // R93 (build_r93_tape_type.cpp): the loaded tape has eight tracks; 0: the firmware's four
typedef int (*OptionAsk)(const Op1fCard* card, unsigned option);
#ifndef OP1F_HOST
extern "C" int __attribute__((weak)) op1f_option(const Op1fCard* card, unsigned option) asm("op1f_option");
#endif
extern "C" void op1f_usb_tracks_frame() OP1F_NAMED("op1f_usb_tracks_frame");
extern "C" void op1f_usb_tracks_frame() {
    OptionAsk ask = &op1f_option;
#ifndef OP1F_HOST
    asm volatile("" : "+d"(ask));
#endif
    const int said = ask ? ask(&op1f_card_8_tracks, OPTION_USB_TRACKS) : ONE_TO_FOUR;
    const unsigned char choice = !op1f_eight_tracks ? (unsigned char)ONE_TO_FOUR : said == FIVE_TO_EIGHT || said == EIGHT_MONO ? (unsigned char)said : (unsigned char)ONE_TO_FOUR;
    if (choice == op1f_usb_choice) return;
    op1f_usb_choice = choice;
    if (!log_budget) return;
    --log_budget;
    op1f_log(3, LOG_FILE, 1, "usb tracks: %s, USB MODE %s", choice == EIGHT_MONO ? "all 8 in mono" : choice == FIVE_TO_EIGHT ? "5-8 in place of 1-4" : "1-4",
             USB_MODE == MODE_2CH ? "2CH, the mix alone" : USB_MODE == MODE_8CH ? "8CH" : "10CH");
}
