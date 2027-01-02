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
// Version 20 (step R67): the ruler too. The same tape picture moves the tape screen's time ruler up: on an emulated
// unit with 8 tracks 19 its ticks lie on the picture's rows 150 to 159 (the stock screen's on 170 to 180). From base
// 61 (the mark op1f_tape_view_2) the record has the ruler's band behind the eight tracks (64 bytes, the ruler at +60),
// and the ruler is a part of its own, OP1F_TAPE_VIEW_RULER: a say reads it only with that bit and bytes 64 or more.
// A base 55 to 60 refuses a say with a bit it does not know, the whole say. So on a base with the second mark 8 tracks
// says the parts ROWS | RULER with bytes 64, the eight lanes and the ruler {top 150, rows 10}; on a base 55 to 60 (the
// first mark alone) it says what 19 said, ROWS with bytes 60 and the eight lanes, the same call to the byte of the 60
// bytes read.
//
// The base's interface, as the base's part states it (the names are the base's; this is the pack's own copy of the
// shapes, until the base's header carries them):
//   op1f_tape_view_1          the mark of the part
//   op1f_tape_view_2          the mark of its second form (base 61 on): the ruler in the record, bytes 64, its part
//                             OP1F_TAPE_VIEW_RULER
//   op1f_tape_view_say(card, parts, view)
//                             says this frame's layout of the parts named (OP1F_TAPE_VIEW_ROWS, OP1F_TAPE_VIEW_TIME,
//                             from base 61 OP1F_TAPE_VIEW_RULER), from the card's frame function; it holds for that
//                             frame and the next, then the base answers stock again. 0: taken; not 0: refused
// All are asked weakly: on a base without the part they are 0, nothing here is called, and 8 tracks is 16 to the byte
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

// The base's shapes (64 bytes from base 61: 60 at base 55, the ruler behind them).
struct Op1fTapeTrack { short top, rows; };           // the first screen row of the track's band, the rows it takes; rows 0: not shown now
struct Op1fTapeView {
    unsigned bytes;                                  // 64 from base 61 (the ruler read), 60 at base 55 (read no further)
    unsigned rows_said;                              // the base's answer: 0 when track[] is the stock screen's own, else the frame it was said in
    unsigned time_said;                              // the same for the time part
    int head;                                        // time: the column of the tape's place
    int left, right;                                 // time: the tracks' area, its first column and the one after its last
    unsigned frames256;                              // time: tape frames a column x 256, never 0
    Op1fTapeTrack track[8];                          // rows: tracks 1 to 8
    Op1fTapeTrack ruler;                             // the ruler part, base 61 on (bytes 64): the band of the tape screen's time ruler
};
enum { OP1F_TAPE_VIEW_ROWS = 1, OP1F_TAPE_VIEW_TIME = 2, OP1F_TAPE_VIEW_RULER = 4 };   // RULER: base 61 on
static_assert(sizeof(Op1fTapeTrack) == 4 && OP1F_PLACE_IN(Op1fTapeTrack, rows) == 2, "a track's band is 4 bytes");
static_assert(sizeof(Op1fTapeView) == 64 && OP1F_PLACE_IN(Op1fTapeView, track) == 28 && OP1F_PLACE_IN(Op1fTapeView, ruler) == 60,
              "the base's tape view is 60 bytes at base 55, the ruler behind them from base 61");

#ifdef OP1F_HOST
extern int mock_tape_view_there;                     // the PC run's stand-ins for what the linker answers on the unit
extern int mock_tape_view_2_there;
#endif
extern "C" const char OP1F_WEAK op1f_tape_view_1 OP1F_NAMED("op1f_tape_view_1");
extern "C" const char OP1F_WEAK op1f_tape_view_2 OP1F_NAMED("op1f_tape_view_2");
extern "C" int OP1F_WEAK op1f_tape_view_say(const Op1fCard* card, unsigned parts, const Op1fTapeView* view) OP1F_NAMED("op1f_tape_view_say");
extern "C" const Op1fCard op1f_card_8_tracks OP1F_NAMED("op1f_card_8_tracks");   // the pack's card (8 tracks/build_r4c_8_tracks_card.s)

enum {
    MODE_TAPE = 2,                                   // the frame's mode: 0 synth, 1 drum, 2 tape, 3 mixer
    FRAME_LEVEL_2_BYTES = 32,                        // a frame that carries `page`
    VIEW_BYTES = 60,                                 // base 55 to 60: 19's record
    VIEW_BYTES_RULER = 64,                           // base 61 on: the ruler read too, with its part's bit
    LANE_TOP = 166,                                  // track 1's band: the lane's row 168, two rows above it
    LANE_PITCH = 7,
    LANE_ROWS = 5,
    RULER_TOP = 150,                                 // the time ruler in 8 tracks' tape picture: its ticks on rows 150 to 159
    RULER_ROWS = 10
};

#define LANE(k) { (short)(LANE_TOP + LANE_PITCH * (k)), (short)LANE_ROWS }
#define LANES { LANE(0), LANE(1), LANE(2), LANE(3), LANE(4), LANE(5), LANE(6), LANE(7) }
// The rows part, the eight lanes; the time part is not said, and holds the stock screen's numbers only so that no word
// of it is out of its range. EIGHT_LANES is 19's record (bytes 60: a base reads no further, the ruler's 0s unread);
// EIGHT_LANES_AND_RULER the same with the ruler, for a base with op1f_tape_view_2.
static const Op1fTapeView EIGHT_LANES = {
    VIEW_BYTES, 0, 0, 240, 0, 480, 282240, LANES, { 0, 0 }
};
static const Op1fTapeView EIGHT_LANES_AND_RULER = {
    VIEW_BYTES_RULER, 0, 0, 240, 0, 480, 282240, LANES, { (short)RULER_TOP, (short)RULER_ROWS }
};
#undef LANES
#undef LANE

extern "C" u32 op1f_tape_view_says OP1F_NAMED("op1f_tape_view_says");           // frames in which the base took the rows
u32 op1f_tape_view_says;
extern "C" u32 op1f_tape_view_refused OP1F_NAMED("op1f_tape_view_refused");     // frames in which it refused them
u32 op1f_tape_view_refused;

extern "C" volatile u32 op1f_tape_lanes OP1F_NAMED("op1f_tape_lanes");   // R93: 1 while the tape screen stands in eight lanes

static int view_there() {
#ifdef OP1F_HOST
    return mock_tape_view_there;
#else
    return &op1f_tape_view_1 != 0 && &op1f_tape_view_say != 0;
#endif
}

static int ruler_there() {                           // base 61 on: the record's second form
#ifdef OP1F_HOST
    return mock_tape_view_2_there;
#else
    return &op1f_tape_view_2 != 0;
#endif
}

// Once a frame, from eight_tracks_frame: the eight lanes said while the tape screen shows (the tape's mode, no pack's
// page over it), with the ruler (its own part) on a base that reads it, nothing otherwise, and nothing on a base without
// the part. A base 55 to 60 is handed 19's say: ROWS alone, the 60 bytes.
extern "C" void op1f_tape_view_frame(const Op1fFrame* now) OP1F_NAMED("op1f_tape_view_frame");
extern "C" void op1f_tape_view_frame(const Op1fFrame* now) {
    if (!view_there() || !op1f_tape_lanes) return;   // R93: a tape of four tracks has the stock screen's layout, which the base knows
    if (now == 0 || now->bytes < (u32)FRAME_LEVEL_2_BYTES || now->mode != (u32)MODE_TAPE || now->page != 0) return;
    const int ruler = ruler_there();
    const unsigned parts = ruler ? (unsigned)(OP1F_TAPE_VIEW_ROWS | OP1F_TAPE_VIEW_RULER) : (unsigned)OP1F_TAPE_VIEW_ROWS;
    const Op1fTapeView* view = ruler ? &EIGHT_LANES_AND_RULER : &EIGHT_LANES;
    if (op1f_tape_view_say(&op1f_card_8_tracks, parts, view) == 0) ++op1f_tape_view_says;
    else ++op1f_tape_view_refused;
}
