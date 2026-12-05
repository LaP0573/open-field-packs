// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R50, the pack 8 tracks (version 17): 8 tracks tells the base which tracks stand where on the tape screen, through
// the base's tape view (base 55 on). A pack that draws on the tracks (marks on a track, say) reads the view from the
// base; a pack that moves the tracks (8 tracks here, the outside pack
// `lanes`) says it. 8 tracks moves tracks 5 to 8 onto the screen: its tape picture (tape.svg, served from the pack)
// has eight lanes, TAPE_TR1 to TAPE_TR8, on the centres 168.5 to 217.5, seven rows apart, and the clip bars of
// 8 tracks/build_f_lanes.s light five rows of each, y - 2 to y + 2 around the lane's row y = 168 + 7 x (track - 1).
// All eight show at once, whichever track is selected.
// So every frame in which the tape screen shows, it says the rows part: track k at the top row 166 + 7 x (k - 1),
// five rows. It never says the time part: 8 tracks moves no column.
//
// The base's interface, as the base's part states it (the names are the base's; this is the pack's own copy of the
// shapes, until the base's header carries them):
//   op1f_tape_view_1          the mark of the part
//   op1f_tape_view_say(card, parts, view)
//                             says this frame's layout of the parts named (OP1F_TAPE_VIEW_ROWS, OP1F_TAPE_VIEW_TIME),
//                             from the card's frame function; it holds for that frame and the next, then the base
//                             answers stock again. 0: taken; not 0: refused
// Both are asked weakly: on a base without the part they are 0, nothing here is called, and 8 tracks is 16 to the byte
// of its sound and its picture.
//
// Threads: the display thread, from eight_tracks_frame (8 tracks/build_r4b_8_tracks_frame.cpp), once a frame. Freestanding:
// nothing divided, nothing of a runtime called. Compiled for the PC with OP1F_HOST (for tests this tree does not hold).

#include "build_r1_card.h"

typedef unsigned int u32;

#ifdef OP1F_HOST
#define OP1F_WEAK
#else
#define OP1F_WEAK __attribute__((weak))
#endif

// The base's shapes (60 bytes).
struct Op1fTapeTrack { short top, rows; };           // the first screen row of the track's band, the rows it takes; rows 0: not shown now
struct Op1fTapeView {
    unsigned bytes;                                  // 60
    unsigned rows_said;                              // the base's answer: 0 when track[] is the stock screen's own, else the frame it was said in
    unsigned time_said;                              // the same for the time part
    int head;                                        // time: the column of the tape's place
    int left, right;                                 // time: the tracks' area, its first column and the one after its last
    unsigned frames256;                              // time: tape frames a column x 256, never 0
    Op1fTapeTrack track[8];                          // rows: tracks 1 to 8
};
enum { OP1F_TAPE_VIEW_ROWS = 1, OP1F_TAPE_VIEW_TIME = 2 };
static_assert(sizeof(Op1fTapeView) == 60, "the base's tape view is 60 bytes");

#ifdef OP1F_HOST
extern int mock_tape_view_there;                     // the PC run's stand-in for what the linker answers on the unit
#endif
extern "C" const char OP1F_WEAK op1f_tape_view_1 OP1F_NAMED("op1f_tape_view_1");
extern "C" int OP1F_WEAK op1f_tape_view_say(const Op1fCard* card, unsigned parts, const Op1fTapeView* view) OP1F_NAMED("op1f_tape_view_say");
extern "C" const Op1fCard op1f_card_8_tracks OP1F_NAMED("op1f_card_8_tracks");   // the pack's card (8 tracks/build_r4c_8_tracks_card.s)

enum {
    MODE_TAPE = 2,                                   // the frame's mode: 0 synth, 1 drum, 2 tape, 3 mixer
    FRAME_LEVEL_2_BYTES = 32,                        // a frame that carries `page`
    VIEW_BYTES = 60,
    LANE_TOP = 166,                                  // track 1's band: the lane's row 168, two rows above it
    LANE_PITCH = 7,
    LANE_ROWS = 5
};

#define LANE(k) { (short)(LANE_TOP + LANE_PITCH * (k)), (short)LANE_ROWS }
// The rows part, the eight lanes; the time part is not said, and holds the stock screen's numbers only so that no word
// of it is out of its range.
static const Op1fTapeView EIGHT_LANES = {
    VIEW_BYTES, 0, 0, 240, 0, 480, 282240,
    { LANE(0), LANE(1), LANE(2), LANE(3), LANE(4), LANE(5), LANE(6), LANE(7) }
};
#undef LANE

extern "C" u32 op1f_tape_view_says OP1F_NAMED("op1f_tape_view_says");           // frames in which the base took the rows
u32 op1f_tape_view_says;
extern "C" u32 op1f_tape_view_refused OP1F_NAMED("op1f_tape_view_refused");     // frames in which it refused them
u32 op1f_tape_view_refused;

static int view_there() {
#ifdef OP1F_HOST
    return mock_tape_view_there;
#else
    return &op1f_tape_view_1 != 0 && &op1f_tape_view_say != 0;
#endif
}

// Once a frame, from eight_tracks_frame: the eight lanes said while the tape screen shows (the tape's mode, no pack's
// page over it), nothing otherwise, and nothing on a base without the part.
extern "C" void op1f_tape_view_frame(const Op1fFrame* now) OP1F_NAMED("op1f_tape_view_frame");
extern "C" void op1f_tape_view_frame(const Op1fFrame* now) {
    if (!view_there()) return;
    if (now == 0 || now->bytes < (u32)FRAME_LEVEL_2_BYTES || now->mode != (u32)MODE_TAPE || now->page != 0) return;
    if (op1f_tape_view_say(&op1f_card_8_tracks, OP1F_TAPE_VIEW_ROWS, &EIGHT_LANES) == 0) ++op1f_tape_view_says;
    else ++op1f_tape_view_refused;
}
