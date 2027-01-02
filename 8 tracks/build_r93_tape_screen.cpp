// Step R93, the pack 8 tracks (version 30): the screens in the layout of the loaded tape, four tracks or eight
// (op1f_eight_tracks, build_r93_tape_type.cpp).
//
//   * The tape screen. Its picture, tape.svg, is one for four lanes (the unit's) and another for eight (ours), and the
//     firmware reads it once, at the start, keeping the parts it found and the places it measured in the screen's
//     object and in a few words of its own. Both pictures are kept here with what the firmware read of each: the
//     second is read by the firmware's own functions at the first frame, and a tape of the other layout exchanges the
//     two sets of words. So the firmware draws each tape as it always draws it, from numbers it measured itself.
//     The pictures of the tape types (tape_4track.svg and the others) are read anew by the firmware at every load of
//     a tape, in the size op1f_art_pick_8_tracks says.
//   * The help screen and the signal flow screen. Their pictures are served in the eight-track form, the parts that
//     move in groups of our own: for four tracks the groups go back where the unit's picture has them and what belongs
//     to tracks 5 to 8 is hidden. The help picture is too large for two to be kept.
//   * The mixer: its picture is the unit's own until the page of tracks 5 to 8 shows, which a tape of four never asks for.
//
// All on the display thread: the exchange in the pack's frame function, before the screen is drawn. Freestanding.

#include "build_r1_card.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef int i32;

#define FN(type, address) ((type)(address))
#define W(address) (*(volatile u32*)(address))
#define FIND_NODE(screen, id) FN(u8* (*)(void*, const char*, int), 0x8fc25cc0u)((screen), (id), 1)
#define MATRIX(node, m) FN(void (*)(void*, const i32*), 0x8c03dbbeu)((node), (m))
#define COLOUR(screen, id) FN(u8* (*)(void*, const char*, int), 0x8fc25ebcu)((screen), (id), 0)
#define LOAD_PICTURE(screen) FN(void (*)(u32), 0x8fc25f98u)(screen)
#define LOG FN(void (*)(int, const char*, int, const char*, ...), 0x8c053a20u)

enum {
    TAPE_SCREEN = (i32)0x84c9fe58u,                      // the tape screen's object
    PICTURE = 4, LOADER = 0xc, STYLE = 0xf0,             // in it: the picture read, who reads it, the tape type's own screen
    DIGITS = 0x34,                                       // and the parts of the track's number, 1 to 4
    NODE_MATRIX = 4, NODE_DISPLAY = 0x5c,                // a picture's part: its place (nine numbers of 22.10 bits), whether it shows
    ONE = 1024
};
static const char FILE_NAME[] = "../src/gui/op1f_tape_screen.cpp";

extern "C" volatile u32 op1f_eight_tracks OP1F_NAMED("op1f_eight_tracks");
extern "C" volatile u32 op1f_tape_lanes OP1F_NAMED("op1f_tape_lanes");   // 1: the tape screen stands in eight lanes
volatile u32 op1f_tape_lanes;

// ---------------------------------------------------------------------------------------------- the tape screen

struct Words { u32 address, count; };
// What the firmware keeps of tape.svg: the screen's own words, its eight functions' places, and the words the screen's
// drawing fills once at its first run (the last three rows), with the guards that say they are filled.
static const Words WORDS[] = {
    { 0x84c9fe5cu, 1 }, { 0x84c9fe64u, 1 }, { 0x84c9fe6cu, 23 }, { 0x84c9fedcu, 19 },
    { 0x84c9ff84u, 1 }, { 0x84c9ff94u, 6 }, { 0x84c9ffb0u, 3 },
};
static const u32 GUARDS[] = { 0x84c9fdf0u, 0x84c9fdf8u, 0x84c9fe00u, 0x84c9fe08u, 0x84c9fe10u, 0x84c9fe40u, 0x84c9fe48u, 0x84c9fe50u };
enum { ROWS = sizeof(WORDS) / sizeof(WORDS[0]), LOCKS = sizeof(GUARDS) / sizeof(GUARDS[0]), KEPT = 54 + LOCKS };
static u32 other[KEPT];                                  // the set that does not show
static u32 loader[2] = { 0, 0x848d9dacu };               // a reader as the screen's own, for the same name: "tape.svg"
static enum { NOT_YET, BOTH, ONE_ALONE } state;
static volatile i32 asked = -1;                          // the layout whose tape.svg is being read, -1: the loaded tape's

// Which tape pictures the unit is to have: 1 ours, 0 its own.
extern "C" int op1f_tape_pictures_eight(const char* name) OP1F_NAMED("op1f_tape_pictures_eight");
extern "C" int op1f_tape_pictures_eight(const char* name) {
    return asked >= 0 && name[4] == '.' ? asked : (i32)op1f_eight_tracks;
}

static void exchange() {
    u32 k = 0;
    for (u32 r = 0; r < (u32)ROWS; ++r)
        for (u32 i = 0; i < WORDS[r].count; ++i, ++k) {
            const u32 at = WORDS[r].address + 4u * i, was = W(at);
            W(at) = other[k];
            other[k] = was;
        }
    for (u32 i = 0; i < (u32)LOCKS; ++i, ++k) {
        const u32 was = W(GUARDS[i]);
        W(GUARDS[i]) = other[k];
        other[k] = was;
    }
}
static u8* clock() { return FIND_NODE((void*)TAPE_SCREEN, "timecode"); }
static void turn() {                                     // the other picture, with what another pack moved and no old number
    i32 m[9];
    u8* from = clock();
    if (from) for (u32 i = 0; i < 9u; ++i) m[i] = ((volatile i32*)(from + NODE_MATRIX))[i];
    exchange();
    u8* to = clock();
    if (from && to) MATRIX(to, m);
    for (u32 i = 0; i < 4u; ++i) {
        u8* digit = (u8*)W((u32)TAPE_SCREEN + DIGITS + 4u * i);
        if (digit) digit[NODE_DISPLAY] = 0;              // the screen shows the one it wants at every update
    }
    op1f_tape_lanes ^= 1u;
}
static void read_other() {
    u32 k = 0;
    for (u32 r = 0; r < (u32)ROWS; ++r)
        for (u32 i = 0; i < WORDS[r].count; ++i) other[k++] = W(WORDS[r].address + 4u * i);
    for (u32 i = 0; i < (u32)LOCKS; ++i) { other[k++] = W(GUARDS[i]); W(GUARDS[i]) = 0; }
    W((u32)TAPE_SCREEN + PICTURE) = 0;
    W((u32)TAPE_SCREEN + LOADER) = (u32)(void*)loader;
    op1f_tape_lanes = op1f_eight_tracks ? 1u : 0u;
    asked = (i32)(op1f_tape_lanes ^ 1u);
    LOAD_PICTURE((u32)TAPE_SCREEN);
    asked = -1;
    if (W((u32)TAPE_SCREEN + PICTURE) == 0) {            // no room: the picture there is stays for every tape
        exchange();
        state = ONE_ALONE;
        LOG(1, FILE_NAME, 1, "the tape screen's second picture could not be read");
        return;
    }
    static const u32 READ[] = { 0x8fc80ebcu, 0x8fc80f3cu, 0x8fc810fcu, 0x8fc811c4u, 0x8fc81650u, 0x8fc81a34u, 0x8fc80c9cu, 0x8fc80e08u };
    for (u32 i = 0; i < sizeof(READ) / sizeof(READ[0]); ++i) FN(void (*)(u32), READ[i])((u32)TAPE_SCREEN);
    exchange();                                          // back to the one the tape has
    state = BOTH;
}
// Once a frame.
extern "C" void op1f_tape_layout_frame() OP1F_NAMED("op1f_tape_layout_frame");
extern "C" void op1f_tape_layout_frame() {
    if (state == NOT_YET) {
        if (W((u32)TAPE_SCREEN + PICTURE) == 0 || W((u32)TAPE_SCREEN + STYLE) == 0) return;   // the screens are not made yet
        read_other();
    }
    if (state == BOTH && op1f_tape_lanes != (op1f_eight_tracks ? 1u : 0u)) turn();
}

// ---------------------------------------------------------------------------------------------- the two others

struct Moved { const char* id; i32 x; };                 // a group of ours, and how far the unit's own place is from it
struct Screen {
    void* picture;
    i32 eight;                                           // the layout it stands in, -1 none yet
};
static void lay(Screen* s, void* screen, const Moved* moved, u32 n, const char* const* fives, u32 fours) {
    void* picture = ((void* volatile*)screen)[1];
    const i32 eight = op1f_eight_tracks != 0;
    if (picture == s->picture && eight == s->eight) return;
    s->picture = picture;
    s->eight = eight;
    i32 m[9] = { ONE, 0, 0, 0, ONE, 0, 0, 0, ONE };
    for (u32 i = 0; i < n; ++i) {
        u8* node = FIND_NODE(screen, moved[i].id);
        m[6] = eight ? 0 : moved[i].x;
        if (node) MATRIX(node, m);
    }
    for (u32 i = 0; i < 3u; ++i) {                       // those of tracks 5 to 8, then those for four tracks alone
        u8* node = fives[i] ? FIND_NODE(screen, fives[i]) : 0;
        if (node) node[NODE_DISPLAY] = (u8)(i < fours ? eight : !eight);
    }
}

extern "C" void op1f_help_layout(void* screen) OP1F_NAMED("op1f_help_layout");
extern "C" void op1f_help_layout(void* screen) {
    static Screen s = { 0, -1 };
    static const Moved MOVED[] = { { "op1f_h4_t2", 79622 }, { "op1f_h4_t3", 157822 }, { "op1f_h4_t4", 236461 } };
    static const char* const SHOWN[3] = { "op1f_h8", 0, 0 };
    lay(&s, screen, MOVED, 3, SHOWN, 1);
}

// The signal flow screen: the lines of four tracks run otherwise than eight's, so the unit's stand in the picture as
// well, and take the colours the firmware gives its own (those lie in our picture's eight).
extern "C" void op1f_flow_layout(void* screen) OP1F_NAMED("op1f_flow_layout");
extern "C" void op1f_flow_layout(void* screen) {
    static Screen s = { 0, -1 };
    static u8* line[4];
    static u8* ours[4];
    static const Moved MOVED[] = {
        { "op1f_f4_in1", 67967 }, { "op1f_f4_in2", 67961 }, { "op1f_f4_in3", 67956 }, { "op1f_f4_in4", 67950 },
        { "op1f_f4_vu1", 67967 }, { "op1f_f4_vu2", 67961 }, { "op1f_f4_vu3", 67956 }, { "op1f_f4_vu4", 67950 },
        { "op1f_f4_warn", -70086 } };
    static const char* const SHOWN[3] = { "op1f_f8_vu", "op1f_f8_lines", "op1f_f4_lines" };
    static const char* const LINES[4][2] = { { "tape0", "op1f_f4_line1" }, { "tape1", "op1f_f4_line2" }, { "tape2", "op1f_f4_line3" }, { "tape3", "op1f_f4_line4" } };
    void* before = s.picture;
    lay(&s, screen, MOVED, 9, SHOWN, 2);
    if (before != s.picture)
        for (u32 i = 0; i < 4u; ++i) {
            const int there = FIND_NODE(screen, LINES[i][0]) != 0 && FIND_NODE(screen, LINES[i][1]) != 0;
            line[i] = there ? COLOUR(screen, LINES[i][0]) : 0;
            ours[i] = there ? COLOUR(screen, LINES[i][1]) : 0;
        }
    if (s.eight) return;
    for (u32 i = 0; i < 4u; ++i)
        if (line[i] && ours[i]) for (u32 b = 0; b < 4u; ++b) ours[i][b] = line[i][b];
}
