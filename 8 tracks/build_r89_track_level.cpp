// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R89, the pack 8 tracks (version 27): another pack sets the level of a track from 5 to 8 (JohnnosRepos's request,
// open-field-packs issue 75, for Mixer Levels, which starts new tapes below the top). One name, for reading there is
// op1f_ext_params since version 21 (8 tracks/build_b_mix.cpp).
//
//   int op1f_track_level_set(int track, unsigned level)
//
// The contract.
//   track   5 to 8, the number the owner sees.
//   level   the track's level on the mixer, on the scale the unit keeps for tracks 1 to 4: 0 to 0x7fffffff, the top,
//           which the mixer shows as 99.
//   1       done. The track plays at that level from the next block of sound on (the mixer ramps to it over the block,
//           as for a knob's turn), op1f_ext_params[track - 5] reads it, the mixer shows it, and it is saved with the
//           tape. A level the track already has is done too, and asks for nothing.
//   0       nothing was changed. Not a track from 5 to 8, a level past the top, or not now. "Not now" ends by itself: the
//           caller tries again at its next frame. It is not now
//             - while the unit changes tapes, from the old tape's close until this pack has taken the new one. A tape just
//               made or copied starts with tracks 5 to 8 at the top, which this pack sets one frame after the unit has
//               loaded it: a level set before that would be gone, and here it is refused instead;
//             - before the first tape of a start was taken;
//             - while the disk mode is open: no tape is loaded then;
//             - on a base that does not hold tracks 5 to 8's levels with the tape: the level would not be saved.
//   Saved   a moment later, as a knob's turn is: in the background, up to about two seconds late when the unit is busy. A
//           level set shortly before the unit leaves a tape, or while it is already writing that tape for the last time
//           (before its close), is answered 1 and may miss that tape's file, as a knob's turn then would: the tape comes
//           back with the level it had before.
//   Which tape. The open one. A caller that means a tape just made (OP1F_KEPT_MADE) and still waits for a 1 gives up
//           when the base tells it of a tape loaded (OP1F_KEPT_LOADED): the next 1 would be on that one.
//   Where   from the pack's frame function (the display thread). Never from the audio thread: it wakes the thread that
//           saves the tape. The mute is not touched: a muted track keeps the level for when it is heard again.
// The levels of tape automation and of any pack joined through op1f_track_gain_join or op1f_track_gain4_join work on top
// of this one, as they do on top of the mixer's knobs. A pack that moves a level all the time joins there instead: this
// level is the tape's, and each new value asks for the tape to be saved.
//
// Beside the sound. The audio thread reads the twelve words of op1f_ext_params once a block, each whole and by itself
// (8 tracks/build_b_play.cpp). One of them is written here, whole: a block has the old level or the new one.
//
// How "not now" is known. The unit's tape load runs on the key thread, above the display thread, so it may come between
// any two instructions here. Its order: the old tape closed (the tape's handle -1), the new one opened (this pack's
// op1f_load_block_map: op1f_tape_opens moves on), its settings read (the base's place: from here on the base has a load
// to tell the packs), its clips read (this pack's op1f_clips_load: op1f_tape_loaded takes op1f_tape_opens' count). At the
// next frame the base tells the packs, and op1f_tape_keeps_frame (8 tracks/build_r4c_tape_keeps.cpp) takes the tape: a tape
// just made has its levels put to the top there. op1f_track_level_frame runs right behind it and finds out whether that
// was the newest load: it reads op1f_tape_loaded, then hands the base the text the base already holds for tracks 5 to
// 8, which the base takes, asking for no save, only while no load waits to be told. Taken, every load up to the count
// read before was told, and so was taken by this pack. A level is set only while the newest open is that one and the
// handle is not -1, looked at and written with the interrupts held off, so that no load comes in between.
// At the start the unit reads the first tape's clips before its settings: there the base holds nothing for tracks 5 to 8
// until the settings are read, and nothing is taken.
//
// How it is saved. As a knob's turn on tracks 5 to 8 is: this pack's next frame finds the word changed and gives the base
// the tape's value (op1f_tape_keeps_frame), and the tape is marked as changed, which has the unit save it. The base asks
// for a save for a changed value itself; the mark here is the knob's.
//
// Freestanding: nothing is divided at run time, nothing of a runtime is called. Compiled for the PC
// with OP1F_HOST by a harness (for tests this tree does not hold) that defines the stand-ins named below before it
// takes this file in.

#include "build_r4b_card.h"

typedef unsigned int u32;
typedef int i32;

#ifndef OP1F_HOST
typedef int (*HandleFn)();
typedef void* (*ObjectFn)();
typedef void (*NotifyFn)(void* object);
#define STOCK_TAPE_HANDLE ((HandleFn)0x8fc21994u)           // the open tape's handle, -1 for none: a word read
#define STOCK_TAPE_MODEL ((ObjectFn)0x8c0c1dd0u)            // the tape's own "changed" object
#define STOCK_NOTIFY ((NotifyFn)0x8fca1ed2u)                // marks it: the tape's settings are written
#define MASK_OFF(mask) asm volatile("cli %0;" : "=d"(mask) : : "memory")
#define MASK_ON(mask) asm volatile("sti %0;" : : "d"(mask) : "memory")
#endif

extern "C" const Op1fCard op1f_card_8_tracks OP1F_NAMED("op1f_card_8_tracks");
extern "C" i32 op1f_ext_params[12] OP1F_NAMED("op1f_ext_params");                 // build_b_mix.cpp: the levels of tracks 5 to 8 first
extern "C" u32 op1f_ext_mix_changes OP1F_NAMED("op1f_ext_mix_changes");           // build_b_mix.cpp: changes of tracks 5 to 8's strip
extern "C" volatile u32 op1f_tape_opens OP1F_NAMED("op1f_tape_opens");            // build_b_storage.cpp: tapes opened since the start
extern "C" volatile u32 op1f_tape_loaded OP1F_NAMED("op1f_tape_loaded");          // build_k_clips.cpp: that count at the last load's clips

enum { FIRST_TRACK = 5, TRACKS = 4, TOP = 0x7fffffff, TEXT_ROOM = 256, LOG_BUDGET = 32, FRAME_DISK_BYTES = 36 };
static const char LOG_FILE[] = "../src/main/ctls/op1f_tape_mix.cpp";              // the knobs' lines' tag; their numbers go to 4
static const char EXT_KEY[] = "op1f_mixer_ext";                                    // the tape's value of tracks 5 to 8's strip

static volatile u32 taken;                                  // op1f_tape_opens' count of the newest load this pack has taken, 0 none
static volatile u32 disk_open;                              // the last frame's word of the disk mode
static u32 log_budget = LOG_BUDGET;
static char text[TEXT_ROOM];

// Once a frame, right behind op1f_tape_keeps_frame, inside the pack's frame function (eight_tracks_frame).
extern "C" void op1f_track_level_frame(const Op1fFrame* now) OP1F_NAMED("op1f_track_level_frame");
extern "C" void op1f_track_level_frame(const Op1fFrame* now) {
    disk_open = now != 0 && now->bytes >= (u32)FRAME_DISK_BYTES ? now->disk : 0u;
    u32 loaded = op1f_tape_loaded;                          // read before the base is asked
    if (loaded == taken) return;
    if (op1f_value_get(&op1f_card_8_tracks, OP1F_KEEP_TAPE, 0, EXT_KEY, text, sizeof text) <= 0) return;   // no tape told yet, or not held
    if (op1f_value_set(&op1f_card_8_tracks, OP1F_KEEP_TAPE, 0, EXT_KEY, text) != 0) return;               // a load waits to be told: at the next frame
    taken = loaded;
}

// The newest tape opened is the one this pack has taken, and it is still open.
static int tape_taken() {
    return taken != 0 && taken == op1f_tape_opens && !disk_open && STOCK_TAPE_HANDLE() != -1;
}

static u32 percent(u32 level) {                             // of the top, 0 to 100, by subtraction
    const u32 step = (u32)TOP / 100u;
    u32 n = 0;
    while (level >= step && n < 100u) { level -= step; ++n; }
    return n;
}

extern "C" int op1f_track_level_set(int track, unsigned level) OP1F_NAMED("op1f_track_level_set");
extern "C" int op1f_track_level_set(int track, unsigned level) {
    u32 j = (u32)track - (u32)FIRST_TRACK;
    if (j >= (u32)TRACKS || level > (u32)TOP) return 0;
    u32 mask;
    i32 was = 0;
    MASK_OFF(mask);
    int done = tape_taken();
    if (done) {
        was = op1f_ext_params[j];
        op1f_ext_params[j] = (i32)level;
    }
    MASK_ON(mask);
    if (!done) return 0;
    if (was == (i32)level) return 1;
    ++op1f_ext_mix_changes;
    STOCK_NOTIFY(STOCK_TAPE_MODEL());
    if (log_budget) {
        --log_budget;
        op1f_log(3, LOG_FILE, 5, "track %d volume %u/100, set by another pack", track, percent(level));
    }
    return 1;
}
