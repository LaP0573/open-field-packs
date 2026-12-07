// The pack tape automation (`levels` until version 8): its display-thread unit. With the TAPE key held on the
// stock tape screen, the red knob shapes a level mark on the selected track at the tape's head, the grey knob its
// fade, a click of the red knob drops it; the marks are painted on the tape screen, and the level line of the
// selected track over it while the key is held.
//
//   * levels_input (the card's input) may come on another thread: it only sets its own words and calls nothing;
//   * levels_frame (the card's frame) does the rest: the marks (build_r41_levels_marks.cpp) changed in the table the
//     audio thread does not read, then levels_live written (build_r41_levels.h); the picture; every log line.
//
// Version 2: the marks are kept with the tape, in its own file, through build_r41_levels_keep.cpp. Once a
// frame, before the knobs, levels_keep_frame takes a tape the base told of (the mark in hand is then let go) and hands
// over the page's changes when no hold is on; each change the page makes live is noted to it (levels_keep_note).
//
// Version 3, the ride: with the tape playing and the TAPE key held, the red knob writes the level move as it
// happens (ride, below). With the tape standing still a hold shapes one mark as before.
//
// Version 4: the sound goes through 8 tracks 16's join, beside sidechain (build_r41_levels_sound.cpp). At
// its first frame levels_frame joins once (levels_sound_join) and says how it went in one line. Not joined (no 8 tracks
// 16 or later, or its list full), the marks are still set and kept but change no sound, and the level view says so in
// a small sign at its top right (NEEDS 8 TRACKS 16).
//
// Version 5: the big number, its fade's text and FULL stand on black boxes painted over the level line and
// the squares, so that the line never runs through them (it crossed the number at levels 13 to 65 and the fade's
// text at 0 to 3); the line right of the number and the head's square stay as they were.
//
// Version 6: on the tape screen at rest a mark's notch leans the way its own change goes, from the level
// it starts from (from8, derived) to its level: rising to the right as a slash, falling as a backslash, upright when it
// changes nothing. The number's box begins at the view's left edge, so that no stub of the
// line shows left of it. Rows and columns are still known only to lane_row, column_of and frame_of.
//
// Version 7: where the marks go follows base 55's tape view, the base's one record of where each tape track
// is drawn and how tape time maps to columns, which a pack that moves the tracks says and this page reads once a frame
// (read_view). Nothing said, or on base 54 and older (the view's names are taken weak), every row and column is the
// stock tape screen's, to the pixel (version 8: eight lanes, see below). A band said places a track's marks (lane_band): 2 rows above and below a band under
// 12 rows (the stock look on its 5), a taller band's own rows, the lean growing with the height up to 8 columns; a
// track the view does not show gets none, and nothing is painted outside the tracks' area. The level view stays where
// it is, at the time scale and head said. The reach for the mark near the head is 4 columns at that scale.
//
// Version 8, a mend: 8 tracks draws the eight tracks at once, one lane each, seven rows apart from row 168
// (its own tape picture and clip bars; a clip on track 5 lies on rows 194 to 198 while track 5 is selected, seen on an
// emulated unit with 8 tracks 16), not two banks of four. Since version 1 the page put tracks 5-8 on tracks 1-4's lanes
// and showed one bank only, by the selected track. Now, with nothing said, track k's lane is centred on row 168 + 7k
// (k from 0) whichever track is selected, no bank rule anywhere; without 8 tracks, tracks 5-8 cannot be selected
// (version 10: and are not shown). With rows said by the tape view, as version 7.
//
// Version 10: the sound on a unit without 8 tracks too. At its first frame levels_sound_join takes 8
// tracks' join where its name is offered (all eight tracks, as version 9), else base 56's (tracks 1 to 4), never both;
// its answer (build_r41_levels.h's LEVELS_JOIN_*) is said in one line, which names the join taken or the list found
// full. Tracks 5 to 8 exist only with 8 tracks (its name offered, joined or full: eight_tracks). Without it a track
// word of 4 to 7 (the stock firmware never sets one) sets and rides no mark and shows no level view, and the marks of
// tracks 5 to 8 a tape holds (made with 8 tracks) stay in the table and the tape's file untouched, not shown, not
// played; tracks 1 to 4, with rows not said, stand on the stock tape screen's four bands: base 55's tape view's stock
// answer where there is one, lane_row's on base 54 and older (the same rows). The sign, NEEDS BASE 56, only when
// neither join is offered; a full list gets its line, no sign.
//
// Version 11 (step R68): on a base that offers the late paint call (base 61, its mark op1f_late_1) the picture (the
// marks' notches and the held level view) is painted from a late function, levels_late, which the base calls after
// every pack's frame function, so that a pack later in the file order that repaints the whole tape screen (themes) no
// longer covers it. At its first frame levels_frame joins it once (LATE_JOIN) and says the answer in one line; joined,
// step 6 keeps what the picture needs in the state (the head, the track, the hold, track_here) and paints nothing, and
// levels_late reads the tape view again (what a pack later in the order says in this frame counts) and paints by the
// same checks (picture). On base 60 and older (the names taken weak), or refused, levels_frame paints as version 10.
// And a mend: a mark never paints onto another track's band. lane_band grows a band under 12 rows by up to 2 rows above
// and 2 below only into the free rows between shown tracks' bands (and inside the picture), where version 10 always
// took 2 each side: on base 61's stock bands (7 rows, 1 free row between) a mark took a row of the next band. With 2
// free rows or more between bands (8 tracks' lanes, base 55's stock bands) the rows are version 10's. A second mend:
// on base 61 (its mark op1f_tape_view_2, taken weak) the record's stock time follows the tape screen's zoom, so
// read_view takes the time said or not, and the marks move with the clips; on base 55 to 60 only when said, as before.
// Nothing else changed: marks, sound, files, keys.
//
// Written straight for OS 1.7.3. No floats (the tempo's float is read as its bits), nothing divided but by a power
// of two, no 64-bit arithmetic, no call of a runtime.

#include "build_r6e_card.h"
#include "build_r41_levels.h"

typedef int i32;
typedef unsigned int u32;

// Where our code meets OS 1.7.3:
#define TEMPO_BITS (*(volatile u32*)0x8490c8fcu)       // the tape's tempo in beats a minute, a float, read as its bits
#define PLACE64 (*(volatile i32*)0x11905a18u)          // the tape's place, in 1/64 frames
#define TRACK_WORD (*(volatile u32*)0x11905a08u)       // the selected track: 0 to 3 tracks 1-4, 4 to 7 tracks 5-8

enum { MODE_TAPE = 2, KEY_TAPE = 4, KNOB_GREY = 2, KNOB_RED = 3, KEY_RED_CLICK = 57 };
enum { INPUT_LEVEL_2 = 36, FRAME_LEVEL_1 = 28, FRAME_LEVEL_4 = 40 };
enum { DETENT_SHIFT = 10 };                            // a detent of a knob is 1024
enum { NEAR = 4410 };                                  // frames: 4 columns of the tape screen
// Version 7: the tape view (read_view). The stock scale, 1,102.5 frames a column x 256; the scale said held to these
// (a quarter frame to 32,767 frames a column), so that column_of's sums stay inside 32 bits; a column further than
// FAR_COLUMNS from the head is held there; a band of TALL_BAND rows or more is marked on its own rows.
enum { SCREEN_W = 480, VIEW_BYTES = 60, STOCK_FRAMES256 = 282240, FRAMES256_LEAST = 64, FRAMES256_MOST = 8388607,
       FAR_COLUMNS = 4096, TALL_BAND = 12, LEAN_MOST = 3 };
enum { SCREEN_H = 224, GROW_MOST = 2 };                // version 11: a band under TALL_BAND rows grows into its free
                                                       // rows, up to 2 above and 2 below, inside the picture's rows
enum { RIDE_LEAP = 16384 };                            // frames: a move of the head forward of less than this in one
                                                       // frame (372 ms) is the tape playing; more is a jump
enum { RIDE_CREEP = 128 };                             // frames: a move forward of less than this in one frame is the
                                                       // tape standing: after the stop key the head creeps on by a few
                                                       // frames a frame (seen on an emulated unit); playing it
                                                       // moves about 1,470 a frame at 30 frames a second
enum { RIDE_MOST = 120 };                              // marks in the table (all tracks) at which a ride puts no more
enum { HEAD_X = 240, VIEW_LEFT = 40, VIEW_RIGHT = 452, LEVEL_BASE = 135 };
enum { SIGN_X = 376, SIGN_Y = 25 };                    // version 10: NEEDS BASE 56 (versions 4 to 9: NEEDS 8 TRACKS
                                                       // 16, then 17, from column 352) in the base's letters at size 1,
                                                       // 13 characters, 77 x 7 pixels: columns 376 to 452, rows 25 to
                                                       // 31, the level view's top right, its right edge where it was,
                                                       // above the guide dots of row 34 (the level line runs from row
                                                       // 36 down) and right of the head's line
static const char NEEDS_TEXT[] = "NEEDS BASE 56";
// Version 5: the black boxes behind the number (two digits at 48 and 96, 42 x 52 each: columns 48 to 137, rows 70 to
// 121), its fade's text (the base's letters at size 2, 8 at most: columns 48 to 141, rows 132 to 145) and FULL
// (columns 146 to 191, rows 108 to 121), each 4 pixels wider all round; the fade's box ends with the view, at row 147.
// Version 6: the number's box from the view's left edge (column 40), where the line left a stub of 4 columns.
enum { NUMBER_BOX_X = VIEW_LEFT, NUMBER_BOX_Y = 66, NUMBER_BOX_W = 146 - VIEW_LEFT, NUMBER_BOX_BOTTOM = 126,
       FADE_BOX_BOTTOM = 148 };
enum { FULL_BOX_X = 142, FULL_BOX_Y = 104, FULL_BOX_W = 54, FULL_BOX_H = 22 };
static const u32 FRAMES_MOST = LEVELS_TICKS * LEVELS_TICK;   // a place at or past this is held to 0

static const char LOG_FILE[] = "op1f/levels_page.cpp";

#define WHITE OP1F_COLOUR(0xff, 0xff, 0xff)
#define BLACK OP1F_COLOUR(0x00, 0x00, 0x00)
#define GUIDE OP1F_COLOUR(0x40, 0x40, 0x40)
#define HEAD_GREY OP1F_COLOUR(0x6e, 0x6e, 0x6e)
static const u32 TRACK_COLOUR[4] = {
    OP1F_COLOUR(0x3c, 0x60, 0x87),                     // blue
    OP1F_COLOUR(0x8a, 0x65, 0x3c),                     // ochre
    OP1F_COLOUR(0xa2, 0xa4, 0xa6),                     // grey
    OP1F_COLOUR(0xe5, 0x28, 0x17),                     // red
};
static const char* const FADE_TEXT[LEVELS_STEPS] = { "CUT", "1/4 BEAT", "1/2 BEAT", "1 BEAT", "2 BEATS", "1 BAR", "2 BARS", "4 BARS", "8 BARS", "16 BARS" };

// The pack's own card, written by tools/pack_build.py from its recipe, which names it after the pack (version 9: tape
// automation).
extern "C" const Op1fCard op1f_card_levels OP1F_NAMED("op1f_card_tape_automation");

// Version 7: base 55's tape view (its header's Op1fTapeView, op1f_tape_view and op1f_tape_view_1), declared here by
// the names it links by, the pinned header not having it yet; taken weak, so that the pack runs on base 54 and older.
struct LevelsTapeTrack { short top, rows; };           // a track's band: its first row, how many rows; 0: not shown
struct LevelsTapeView {
    u32 bytes, rows_said, time_said;                   // 60; a part's word 0: the stock tape screen's, else said
    i32 head, left, right;                             // time: the tape's place's column; the tracks' area
    u32 frames256;                                     // time: tape frames a column x 256
    LevelsTapeTrack track[8];                          // rows: tracks 1 to 8
};
static_assert(sizeof(LevelsTapeTrack) == 4 && OP1F_PLACE_IN(LevelsTapeTrack, rows) == 2 && sizeof(LevelsTapeView) == 60 &&
              OP1F_PLACE_IN(LevelsTapeView, rows_said) == 4 && OP1F_PLACE_IN(LevelsTapeView, time_said) == 8 &&
              OP1F_PLACE_IN(LevelsTapeView, head) == 12 && OP1F_PLACE_IN(LevelsTapeView, left) == 16 &&
              OP1F_PLACE_IN(LevelsTapeView, right) == 20 && OP1F_PLACE_IN(LevelsTapeView, frames256) == 24 &&
              OP1F_PLACE_IN(LevelsTapeView, track) == 28, "base 55's tape view is 60 bytes");
extern "C" const char levels_view_mark OP1F_NAMED("op1f_tape_view_1") __attribute__((weak));
extern "C" const LevelsTapeView* levels_view_get(void) OP1F_NAMED("op1f_tape_view") __attribute__((weak));
// The record that holds in this frame, or 0 on a base without it.
#define TAPE_VIEW_NOW (&levels_view_mark != 0 ? levels_view_get() : (const LevelsTapeView*)0)
// Version 11: base 61's second mark of the tape view (op1f_tape_view_2), taken weak: there the record's stock time
// follows the tape screen (read_view takes it said or not).
extern "C" const char levels_view_mark_2 OP1F_NAMED("op1f_tape_view_2") __attribute__((weak));
#define TAPE_VIEW_FOLLOWS (&levels_view_mark_2 != 0)

// Version 11: base 61's late paint call (its header's op1f_late_1, op1f_late_join and Op1fLateFn), declared here by the
// names it links by, taken weak, so that the pack runs on base 60 and older (there it paints from levels_frame).
typedef void (*LevelsLateFn)(const Op1fFrame* now);
extern "C" const char levels_late_mark OP1F_NAMED("op1f_late_1") __attribute__((weak));
extern "C" int levels_late_join(const Op1fCard* card, LevelsLateFn fn) OP1F_NAMED("op1f_late_join") __attribute__((weak));
// The join's answer: 1 joined, 0 refused, -1 on a base without the call (nothing asked).
#define LATE_JOIN(card, fn) (&levels_late_mark != 0 ? levels_late_join(card, fn) : -1)

// Written by the input function only; the frame function reads them. The turns and clicks are running totals: the
// frame function keeps how much of each it has used, so the two threads never write the same word.
static volatile u32 held;                              // 1 while the TAPE key is down in tape mode
static volatile i32 grey_total, red_total;             // the turns of the grey and red knobs while held, 1024 a detent
static volatile u32 clicks_total;                      // clicks of the red knob while held

// The frame function's own.
static struct {
    u32 started, said_blocks, was_held, full_said;
    u32 joined;                                        // version 4: the join's answer at the first frame (version 10:
                                                       // which join, LEVELS_JOIN_*)
    i32 grey_used, red_used;
    u32 clicks_used;
    u32 have_mark, mark_track, mark_at;                // the hold's mark, by its track and place
    u32 last_head;                                     // the head at the last frame
    u32 riding, ride_track, seen;                      // version 3: a ride on, its track, the head it has taken to
    u32 ride_travel;                                   // the head's move in the ride's last playing frame
    u32 ride_written, ride_dropped, ride_full_said;    // the ride's marks put, marks taken away, its FULL line said
    u32 late;                                          // version 11: 1 when joined to the base's late call (base 61)
    u32 paint_head, paint_track, paint_held, paint_here;   // version 11: what step 6 paints by, kept for levels_late
} state;

// Version 7: the tape view as read at this frame (read_view): each part the base's record when a pack said it, else
// the stock tape screen's.
static struct {
    u32 rows, time;                                    // 1: that part said
    u32 bands;                                         // version 10: 1 when top and high hold the record's bands, said
                                                       // or its stock answer (base 55 on)
    i32 head, left, right;                             // time: stock 240, 0, 480
    u32 frames256, near;                               // time; near: frames of 4 columns, a tick at least (stock NEAR)
    i32 top[8], high[8];                               // rows: each track's band
} view;

// A key or a knob. Calls nothing, writes only its own words.
extern "C" int levels_input(const Op1fInput* e) OP1F_NAMED("levels_input");
extern "C" int levels_input(const Op1fInput* e) {
    if (e->bytes < (u32)INPUT_LEVEL_2) return 0;
    if (e->mode != (u32)MODE_TAPE) { held = 0; return 0; }
    u32 down = (e->what == (u32)OP1F_DOWN || e->what == (u32)OP1F_DOWN_SHIFT) ? 1u : 0u;
    if (e->what != (u32)OP1F_TURN && e->key == (u32)KEY_TAPE) {
        if (down) { held = 1; return OP1F_SEEN; }
        if (e->what == (u32)OP1F_UP) held = 0;
        return 0;
    }
    if (!held) return 0;
    if (e->what == (u32)OP1F_TURN) {
        if (e->key == (u32)KNOB_GREY) { grey_total = grey_total + e->turn; return 1; }
        if (e->key == (u32)KNOB_RED) { red_total = red_total + e->turn; return 1; }
        return 0;
    }
    if (down && e->key == (u32)KEY_RED_CLICK) { clicks_total = clicks_total + 1u; return 1; }
    return 0;
}

// n / d by shifting and subtracting (as the duck does); d == 0 gives 0.
static u32 udiv(u32 n, u32 d) {
    if (d == 0) return 0;
    u32 q = 0, r = 0;
    for (int i = 31; i >= 0; --i) {
        r = (r << 1) | ((n >> i) & 1u);
        if (r >= d) { r -= d; q |= 1u << i; }
    }
    return q;
}

// Frames a beat from the tape's tempo, in whole numbers as the duck: the tempo x 10 rounded, held to 20.0 - 999.0,
// then 44100 x 60 x 10 divided by it. The float's bits: sign, 8 bits of exponent, 23 of fraction.
static u32 beat_frames() {
    u32 bits = TEMPO_BITS;
    u32 power = (bits >> 23) & 0xffu;
    u32 bpm10;
    if ((bits >> 31) != 0 || power < 127u) {
        bpm10 = 200;                                   // under one beat a minute, or below zero: the lowest
    } else if (power >= 150u) {
        bpm10 = 9990;                                  // far above any tempo
    } else {
        u32 tenfold = ((bits & 0x7fffffu) | 0x800000u) * 10u;         // under 2^28
        u32 shift = 150u - power;                                      // 1 to 23
        bpm10 = ((tenfold >> (shift - 1u)) + 1u) >> 1;                 // rounded to the nearest
    }
    if (bpm10 < 200u) bpm10 = 200u;
    if (bpm10 > 9990u) bpm10 = 9990u;
    return udiv(26460000u, bpm10);
}

// The row a track's lane is centred on in the tape screen. Version 8: every track its own, seven rows apart from row
// 168, all eight shown whichever track is selected, as 8 tracks draws them (before it, tracks 5-8 were put on tracks
// 1-4's lanes and shown only while one of them was selected).
static int lane_row(u32 track) {
    return 168 + 7 * (int)(track & 7u);
}

// Version 7: the tape view read, once a frame, before anything is placed. A part not said (or no view: base 54 and
// older) keeps the stock tape screen's numbers; a time scale said is held to FRAMES256_LEAST - FRAMES256_MOST, its
// area to the screen and its head to FAR_COLUMNS off it, so that no sum below passes 32 bits.
// Version 10: the bands are read whether said or not (not said, the record's stock answer: tracks 1 to 4 on the stock
// tape screen's four bands, tracks 5 to 8 rows 0), for lane_band without 8 tracks.
// Version 11, a mend: on base 61 on (TAPE_VIEW_FOLLOWS) the record's stock time is the tape screen's own, read from it
// each frame (its zoom, where the tape's place is drawn), so its time is taken when said or not; on base 55 to 60 only
// when said (their stock time was a constant 40 columns a second at column 240).
static void read_view() {
    const LevelsTapeView* v = TAPE_VIEW_NOW;
    view.rows = 0;
    view.time = 0;
    view.bands = 0;
    view.head = HEAD_X;
    view.left = 0;
    view.right = SCREEN_W;
    view.frames256 = STOCK_FRAMES256;
    view.near = NEAR;
    if (v == 0 || v->bytes < (u32)VIEW_BYTES) return;
    view.bands = 1;
    for (u32 t = 0; t < 8u; ++t) {
        view.top[t] = v->track[t].top;
        view.high[t] = v->track[t].rows;
    }
    if (v->rows_said != 0) view.rows = 1;
    if ((v->time_said != 0 || TAPE_VIEW_FOLLOWS) && v->frames256 != 0 && v->right > v->left) {
        u32 f = v->frames256;
        if (f < (u32)FRAMES256_LEAST) f = (u32)FRAMES256_LEAST;
        if (f > (u32)FRAMES256_MOST) f = (u32)FRAMES256_MOST;
        view.time = 1;
        view.frames256 = f;
        view.near = f >> 6;                            // 4 columns: 4 x frames256 / 256
        if (view.near < LEVELS_TICK) view.near = LEVELS_TICK;
        view.head = v->head < -FAR_COLUMNS ? -FAR_COLUMNS : v->head > FAR_COLUMNS ? FAR_COLUMNS : v->head;
        view.left = v->left < 0 ? 0 : v->left;
        view.right = v->right > SCREEN_W ? SCREEN_W : v->right;
    }
}

// Version 10: 8 tracks is on the unit when its join's name is offered (the join answered joined or full): only then do
// tracks 5 to 8 exist.
static u32 eight_tracks() {
    return state.joined == (u32)LEVELS_JOIN_EIGHT || state.joined == (u32)LEVELS_JOIN_EIGHT_FULL ? 1u : 0u;
}

// Version 7: the rows of a track's marks on the tape screen: answers how many and sets *top to the first, 0 when the
// track is not shown. Rows not said: the stock lane, 9 rows on lane_row's centre (version 8: all eight tracks, whichever
// is selected). Said: a band under TALL_BAND rows with 2 rows above and below it (the stock look on a band of 5), a
// taller one its own rows; rows 0, not shown. Version 10, without 8 tracks: tracks 5 to 8 not shown, said or not;
// tracks 1 to 4, rows not said, on the record's stock bands by the rule for said ones (base 55 on: top rows 166, 173,
// 180, 187, 5 rows each, which it makes lane_row's 9 rows from lane_row - 4), else (base 54 and older) on lane_row's.
// Version 11, a mend: a band under TALL_BAND rows grows by up to GROW_MOST rows above and up to GROW_MOST below, but
// only into free rows: never onto another shown track's band (on_other_band), nor past the picture's rows 0 to 223.
// Bands with GROW_MOST free rows or more between them (8 tracks' and base 55's: 5 rows, 2 free) give the rows of
// version 10; base 61's stock bands (7 rows, 1 free) give track 1 rows 185 to 194, tracks 2 and 3 a row each side,
// track 4 a row above and two below. A band of TALL_BAND rows or more: its own rows, as before.
static u32 on_other_band(int row, u32 track, u32 eight) {
    for (u32 t = 0; t < 8u; ++t) {
        if (t == (track & 7u) || (!eight && t >= 4u) || view.high[t] <= 0) continue;   // not shown: no band
        if (row >= view.top[t] && row < view.top[t] + view.high[t]) return 1;
    }
    return 0;
}
static int lane_band(u32 track, int* top) {
    u32 eight = eight_tracks();
    if (!eight && (track & 7u) >= 4u) return 0;
    if (!view.rows && (eight || !view.bands)) {
        *top = lane_row(track) - 4;
        return 9;
    }
    int first = view.top[track & 7u], rows = view.high[track & 7u];
    if (rows <= 0) return 0;
    if (rows < TALL_BAND) {
        int up = 0, down = 0;
        while (up < GROW_MOST && first - up - 1 >= 0 && !on_other_band(first - up - 1, track, eight)) ++up;
        while (down < GROW_MOST && first + rows + down < SCREEN_H && !on_other_band(first + rows + down, track, eight))
            ++down;
        *top = first - up;
        return rows + up + down;
    }
    *top = first;
    return rows;
}

// The screen's column of a frame. Stock: 40 columns a second, the head at column 240 (2 / 2205 of a column a frame).
// Version 7, a time scale said: the view's head + (frame - head) x 256 / frames256, rounded, by udiv twice (the whole
// frames256 in the distance first, then the rest x 256, which stays under 2^31 with frames256 under 2^23); a column
// further than FAR_COLUMNS from the head is held there.
static int column_of(u32 frame, u32 head) {
    u32 d = frame >= head ? frame - head : head - frame;
    if (d >= FRAMES_MOST) d = FRAMES_MOST - 1u;
    int c;
    if (!view.time) {
        c = (int)((((d >> 4) * 951u) + 32768u) >> 16);
        return frame >= head ? HEAD_X + c : HEAD_X - c;
    }
    u32 f = view.frames256, whole = udiv(d, f);
    if (whole >= (u32)(FAR_COLUMNS >> 8)) c = FAR_COLUMNS;
    else c = (int)((whole << 8) + udiv(((d - whole * f) << 8) + (f >> 1), f));
    return frame >= head ? view.head + c : view.head - c;
}

// The frame at a column of the screen, 0 for one before the tape's start. Version 7, a time scale said: head + (column
// - the view's head) x frames256 / 256, its high bytes and its low byte apart (no product past 2^28).
static u32 frame_of(int column, u32 head) {
    if (!view.time) {
        i32 f = (i32)head + (((column - HEAD_X) * 2205) >> 1);
        return f < 0 ? 0u : (u32)f;
    }
    i32 n = column - view.head;
    u32 a = (u32)(n < 0 ? -n : n);
    if (a > (u32)FAR_COLUMNS) a = (u32)FAR_COLUMNS;
    u32 off = a * (view.frames256 >> 8) + ((a * (view.frames256 & 255u)) >> 8);
    if (n >= 0) return head + off;
    return off > head ? 0u : head - off;
}

// A level x 256 as the row of the level view: 99 at row 36, 0 at row 135.
static int level_row(u32 level8) {
    return LEVEL_BASE - (int)((level8 + 128u) >> 8);
}

// Whole detents not yet used of a running total of turns, the remainder left for later.
static i32 take_detents(i32 total, i32* used) {
    i32 d = total - *used;
    i32 n = d >= 0 ? (d >> DETENT_SHIFT) : -((-d) >> DETENT_SHIFT);
    *used = *used + (n << DETENT_SHIFT);
    return n;
}

// One table copied into the other, word by word (through a volatile pointer, so no runtime copy is called).
static void copy_table(LevelsTable* to, const LevelsTable* from) {
    const u32* s = (const u32*)from;
    volatile u32* d = (volatile u32*)to;
    for (u32 i = 0; i < (u32)(sizeof(LevelsTable) >> 2); ++i) d[i] = s[i];
}

// The table the audio thread does not read, made a copy of the live one.
static LevelsTable* other_table() {
    LevelsTable* other = &levels_tables[(levels_live & 1u) ^ 1u];
    copy_table(other, &levels_tables[levels_live & 1u]);
    return other;
}

// The other table made the live one.
static void make_live(const LevelsTable* table) {
    levels_live = table == &levels_tables[1] ? 1u : 0u;
}

// The mark in hand let go (another track picked, a ride started or ended, a new ride mark in its place): dropped when
// it changes nothing, as end_hold drops one, with no line of its own (a ride counts it in its end line). Works on
// `table`, the copy being changed, or 0 for none yet; answers the copy changed, or `table` as it was.
static LevelsTable* let_go(LevelsTable* table) {
    if (state.have_mark) {
        const LevelsTable* cur = table != 0 ? table : &levels_tables[levels_live & 1u];
        int index = levels_find(cur, (int)state.mark_track, state.mark_at, 0);
        if (index >= 0 && levels_idle(cur, index)) {
            if (table == 0) table = other_table();
            levels_drop(table, index);
            state.ride_dropped = state.ride_dropped + 1u;
        }
    }
    state.have_mark = 0;
    return table;
}

// The knobs' work of this frame on the hold's mark. Answers 1 when it wrote a line.
static u32 shape_mark(u32 track, u32 head, i32 red, i32 grey, u32 clicks) {
    LevelsTable* table = 0;
    if (state.have_mark && state.mark_track != track) table = let_go(0);   // another track was picked in this hold
    const LevelsTable* cur = table != 0 ? table : &levels_tables[levels_live & 1u];
    u32 changed = table != 0 ? 1u : 0u, said = 0;
    int index = -1;
    if (state.have_mark) {
        index = levels_find(cur, (int)state.mark_track, state.mark_at, 0);
        if (index < 0) state.have_mark = 0;
    }
    if (!state.have_mark) {
        index = levels_find(cur, (int)track, head, view.near);
        if (index >= 0) {
            state.have_mark = 1;
            state.mark_track = cur->marks[index].track;
            state.mark_at = cur->marks[index].at;
        } else if (red != 0) {
            u32 now8 = levels_level8(cur, (int)track, head);
            if (table == 0) table = other_table();
            index = levels_put(table, (int)track, head, (int)((now8 + 128u) >> 8), 0);
            if (index >= 0) {
                state.have_mark = 1;
                state.mark_track = track;
                state.mark_at = table->marks[index].at;
            } else if (!state.full_said) {
                state.full_said = 1;
                op1f_log(3, LOG_FILE, 3, "levels: no room for a mark on track %u, %u marks", track + 1u, table->count);
                said = 1;
            }
        }
    }
    if (state.have_mark) {
        if (table == 0) table = other_table();
        changed = 1;
        said = 1;
        if (clicks) {
            levels_drop(table, index);
            state.have_mark = 0;
            op1f_log(3, LOG_FILE, 4, "levels: track %u at %u dropped, %u marks", state.mark_track + 1u, state.mark_at,
                     table->count);
        } else {
            const LevelsMark* m = &table->marks[index];
            i32 level = (i32)m->level + ((red >= 2 || red <= -2) ? red * 4 : red);
            i32 step = (i32)m->step + grey;
            if (level < 0) level = 0;
            if (level > LEVELS_FULL) level = LEVELS_FULL;
            if (step < 0) step = 0;
            if (step > LEVELS_STEPS - 1) step = LEVELS_STEPS - 1;
            levels_set(table, index, level, step);
            op1f_log(3, LOG_FILE, 5, "levels: track %u at %u: level %u step %u, %u marks", state.mark_track + 1u,
                     state.mark_at, (u32)level, (u32)step, table->count);
        }
    }
    if (changed) {
        make_live(table);
        levels_keep_note();
    }
    return said;
}

// Version 3, the ride. The tape playing and the TAPE key held, the first red turn of the hold starts it on
// the selected track; from then until the key comes up (or another track is picked, or the head stands still for a
// frame), every frame in which the tape plays is the ride's:
//   * the marks of its track the head passed since the last frame, or is about to pass, are taken away, but the
//     ride's mark in hand, so a ride writes over older moves (and frees room in the table);
//   * a mark in hand let go (the ride starts or ends, a new ride mark takes its place) is dropped when it changes
//     nothing (let_go);
//   * a turn changes the level of the mark in hand while the head is within its gap, so the sound follows the knob at
//     once; past the gap it puts a new mark at the head (its tick, never after the head), faded over its gap, so the
//     line glides; a turn that leaves the level where it was (held at 0 or 99) puts nothing;
//   * the gap grows as the table fills (ride_step); at RIDE_MOST marks no new mark is put (FULL on the screen, one
//     line), the mark in hand may still change.
// The grey knob and the red clicks are let go in a ride frame (levels_frame takes them and hands them to nothing): a
// ride's fades are its gaps, and nothing in it is clicked away. Lines: one when the ride starts, one when it ends, one
// when it is full; never one a frame.

// The fade step of a new ride mark, its gap, from the marks in the table: longer as the table fills.
static i32 ride_step(u32 count) {
    if (count < 64u) return 1;                         // a quarter beat
    if (count < 96u) return 2;                         // half a beat
    if (count < 112u) return 3;                        // a beat
    return 4;                                          // two beats, up to RIDE_MOST
}

// The ride's frame: the head moved forward from the last frame's place (or, `jump` 1, it jumped: a loop's return,
// reverse, a leap; then no turn). `ahead`: how far past the head older marks count as passed (levels_frame's step 4).
// Answers 1 when it wrote a line.
static u32 ride(u32 track, u32 head, u32 ahead, i32 red, u32 jump) {
    u32 said = 0;
    LevelsTable* table = 0;
    if (!state.riding) {
        state.riding = 1;
        state.ride_track = track;
        state.seen = head;
        state.ride_written = 0;
        state.ride_dropped = 0;
        state.ride_full_said = 0;
        op1f_log(3, LOG_FILE, 6, "levels: a ride on track %u from %u, %u marks", track + 1u, head,
                 levels_tables[levels_live & 1u].count);
        said = 1;
        table = let_go(table);                         // a mark shaped on the standing tape in this hold
    }
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    const LevelsTable* cur = table != 0 ? table : live;

    // 1. The marks the head passed taken away (after a jump: none passed, from the landing place on), and with them
    //    those just ahead of it, up to `ahead` past the head: a mark this close ahead counts as passed, for the audio
    //    thread would play it until the next frame takes it away (a cut to 0 heard for a frame, a dropout and a
    //    click). Never the mark in hand. From the top down, so that an index of the table read still names the same
    //    mark in the copy.
    u32 low = jump ? head : state.seen + 1u;
    for (u32 i = (jump && ahead == 0) ? 0u : cur->count; i > 0; --i) {   // a jump with no look-ahead takes nothing
        const LevelsMark* m = &cur->marks[i - 1u];
        if (m->track != track || m->at < low || m->at > head + ahead) continue;
        if (state.have_mark && state.mark_track == track && state.mark_at == m->at) continue;
        if (table == 0) table = other_table();
        levels_drop(table, (int)(i - 1u));
        state.ride_dropped = state.ride_dropped + 1u;
    }
    state.seen = head;

    // 2. The turn, from the knob's level: the mark in hand's, or at the ride's first mark the level at the head.
    if (red != 0 && !jump) {
        cur = table != 0 ? table : live;
        int index = state.have_mark && state.mark_track == track ? levels_find(cur, (int)track, state.mark_at, 0) : -1;
        if (index < 0) state.have_mark = 0;
        i32 from = index >= 0 ? (i32)cur->marks[index].level : (i32)((levels_level8(cur, (int)track, head) + 128u) >> 8);
        i32 level = from + ((red >= 2 || red <= -2) ? red * 4 : red);
        if (level < 0) level = 0;
        if (level > LEVELS_FULL) level = LEVELS_FULL;
        if (level != from) {
            const LevelsMark* m = index >= 0 ? &cur->marks[index] : 0;
            if (m != 0 && head >= m->at && head - m->at < m->fade) {
                if (table == 0) table = other_table();
                levels_set(table, index, level, (int)table->marks[index].step);
            } else if (cur->count >= (u32)RIDE_MOST) {
                if (!state.ride_full_said) {
                    state.ride_full_said = 1;
                    op1f_log(3, LOG_FILE, 7, "levels: the ride on track %u at %u is full: %u marks, no more put", track + 1u,
                             head, cur->count);
                    said = 1;
                }
            } else {
                table = let_go(table);                 // the mark in hand, replaced by the new one
                if (table == 0) table = other_table();
                u32 at = head & ~(LEVELS_TICK - 1u);
                i32 step = ride_step(table->count);
                int put = levels_find(table, (int)track, at, 0);      // an older mark on that very tick: taken over
                if (put >= 0) levels_set(table, put, level, step);
                else put = levels_put(table, (int)track, at, level, step);
                if (put >= 0) {
                    state.have_mark = 1;
                    state.mark_track = track;
                    state.mark_at = at;
                    state.ride_written = state.ride_written + 1u;
                }
            }
        }
    }
    if (table != 0) {
        make_live(table);
        levels_keep_note();
    }
    return said;
}

// The ride is over (the key came up, another track was picked, the tape stood still): its mark in hand let go.
// Answers 1: it wrote a line.
static u32 ride_end() {
    LevelsTable* table = let_go(0);
    if (table != 0) {
        make_live(table);
        levels_keep_note();
    }
    state.riding = 0;
    op1f_log(3, LOG_FILE, 8, "levels: the ride on track %u ended at %u: %u marks put, %u taken away, %u marks",
             state.ride_track + 1u, state.seen, state.ride_written, state.ride_dropped,
             levels_tables[levels_live & 1u].count);
    return 1;
}

// The hold is over: its mark dropped when it changes nothing (in a ride, by ride_end, said in its end line). Answers
// 1 when it wrote a line.
static u32 end_hold() {
    u32 said = 0;
    if (state.riding) {
        said = ride_end();
    } else if (state.have_mark) {
        const LevelsTable* live = &levels_tables[levels_live & 1u];
        int index = levels_find(live, (int)state.mark_track, state.mark_at, 0);
        if (index >= 0 && levels_idle(live, index)) {
            LevelsTable* table = other_table();
            levels_drop(table, index);
            make_live(table);
            levels_keep_note();
            op1f_log(3, LOG_FILE, 4, "levels: track %u at %u dropped, %u marks", state.mark_track + 1u, state.mark_at,
                     table->count);
            said = 1;
        }
    }
    state.have_mark = 0;
    state.full_said = 0;
    state.grey_used = grey_total;
    state.red_used = red_total;
    state.clicks_used = clicks_total;
    return said;
}

// A mark's square in the level view: 7 x 7 in the track's colour, black or white inside.
static void paint_square(void* canvas, int x, int y, u32 colour, u32 lit) {
    op1f_paint_box(canvas, x - 3, y - 3, 7, 7, colour);
    op1f_paint_box(canvas, x - 2, y - 2, 5, 5, lit ? WHITE : BLACK);
}

// The level view of the selected track, over the tape's picture, while the TAPE key is held.
static void paint_view(void* canvas, const LevelsTable* live, u32 track, u32 head) {
    u32 colour = TRACK_COLOUR[track & 3u];
    op1f_paint_box(canvas, 40, 21, 416, 127, BLACK);
    op1f_paint_box(canvas, 40, 19, 145, 2, BLACK);
    op1f_paint_box(canvas, 296, 19, 160, 2, BLACK);
    for (int x = VIEW_LEFT; x <= VIEW_RIGHT; x += 4) {
        op1f_paint_box(canvas, x, 34, 1, 1, GUIDE);
        op1f_paint_box(canvas, x, 137, 1, 1, GUIDE);
    }
    // Version 7: the head where the view says, its line and square only inside the level view.
    u32 head_shown = view.head >= VIEW_LEFT && view.head <= VIEW_RIGHT ? 1u : 0u;
    if (head_shown) op1f_paint_box(canvas, view.head, 24, 2, 124, HEAD_GREY);

    // The level line, from its corners: the window's edges, each mark's place, each fade's end before the next mark.
    u32 left = frame_of(VIEW_LEFT, head), right = frame_of(VIEW_RIGHT, head);
    int x0 = VIEW_LEFT, y0 = level_row(levels_level8(live, (int)track, left));
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        if (m->track != track) continue;
        if (m->at > left && m->at < right) {
            int x = column_of(m->at, head), y = level_row(levels_level8(live, (int)track, m->at));
            op1f_paint_line(canvas, x0, y0, x, y, 2, colour);
            x0 = x; y0 = y;
        }
        u32 end = m->at + m->fade;
        u32 before_next = (i + 1u < live->count && live->marks[i + 1u].track == track) ? live->marks[i + 1u].at : 0xffffffffu;
        if (end < before_next && end > left && end < right) {
            int x = column_of(end, head), y = level_row(levels_level8(live, (int)track, end));
            op1f_paint_line(canvas, x0, y0, x, y, 2, colour);
            x0 = x; y0 = y;
        }
    }
    op1f_paint_line(canvas, x0, y0, VIEW_RIGHT, level_row(levels_level8(live, (int)track, right)), 2, colour);

    // The marks' squares, lit for the hold's mark and one at the head.
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        if (m->track != track) continue;
        int x = column_of(m->at, head);
        if (x < VIEW_LEFT || x > VIEW_RIGHT) continue;
        u32 near = (m->at >= head ? m->at - head : head - m->at) <= view.near ? 1u : 0u;
        u32 mine = state.have_mark && state.mark_track == track && state.mark_at == m->at ? 1u : 0u;
        paint_square(canvas, x, level_row(m->from8), colour, near | mine);
    }

    // Where the head crosses the line. The number: the level the mark in hand goes to (what the red knob sets) with
    // its fade under it, or, with no mark in hand, the level at the head. In a ride on a table too full for another
    // mark, FULL beside the number.
    u32 now8 = levels_level8(live, (int)track, head);
    int y = level_row(now8);
    if (head_shown) op1f_paint_box(canvas, view.head - 2, y - 2, 5, 5, WHITE);
    int index = -1;
    if (state.have_mark && state.mark_track == track) index = levels_find(live, (int)track, state.mark_at, 0);
    if (index < 0) index = levels_find(live, (int)track, head, view.near);
    // Version 5: the number, its fade and FULL on black boxes painted over the line and the squares, a margin of 4
    // round the digits and the letters, so that they read at every level; the head's square and the line right of
    // the number are outside them.
    op1f_paint_box(canvas, NUMBER_BOX_X, NUMBER_BOX_Y, NUMBER_BOX_W, index >= 0 ? FADE_BOX_BOTTOM - NUMBER_BOX_Y
                   : NUMBER_BOX_BOTTOM - NUMBER_BOX_Y, BLACK);
    if (state.riding && state.ride_track == track && live->count >= (u32)RIDE_MOST)
        op1f_paint_box(canvas, FULL_BOX_X, FULL_BOX_Y, FULL_BOX_W, FULL_BOX_H, BLACK);
    // The number in the stock mixer's thin digits (build_r41_levels_digits.cpp: two digits, 90 x 52 pixels).
    levels_paint_number(canvas, 48, 70, index >= 0 ? (u32)live->marks[index].level : (now8 + 128u) >> 8, colour);
    if (state.riding && state.ride_track == track && live->count >= (u32)RIDE_MOST)
        op1f_paint_text(canvas, 146, 108, "FULL", WHITE, 2);
    if (index >= 0) op1f_paint_text(canvas, 48, 132, FADE_TEXT[live->marks[index].step], colour, 2);

    // Version 4: not joined, the marks change no sound; a small sign says what is needed. Version 10: only when neither
    // join is offered (a full list has its line at the first frame, no sign).
    if (state.joined == (u32)LEVELS_JOIN_NONE) op1f_paint_text(canvas, SIGN_X, SIGN_Y, NEEDS_TEXT, WHITE, 1);
}

// A mark's notch on its lane, nine rows on the lane's centre row. Upright (lean 0): two columns, x and x + 1. Since
// version 6 leaning, two columns thick, a column every two rows, the centre row on x and x + 1 as the upright one:
// lean 1 rises to the right as a slash (its top two rows at x + 2, its bottom two at x - 2), lean -1 falls as a
// backslash.
// Six columns wide, as many pixels as the upright notch (18); the base cuts a box at the screen's edges.
// Version 7: `high` rows from `top` (9 on the stock lane, the picture above to the pixel), each box cut to the tracks'
// area. The lean takes k steps each way, k = (high - 1) / 4 held to LEAN_MOST (4 to 8 columns wide; no lean under 5
// rows): k steps of s rows above the middle, k below, the middle the rows left (1 to 2k), s = (high - 1) / 2k by udiv.
static void notch_box(void* canvas, int x, int y, int w, int h) {
    if (x < view.left) { w -= view.left - x; x = view.left; }
    if (x + w > view.right) w = view.right - x;
    if (w > 0 && h > 0) op1f_paint_box(canvas, x, y, w, h, WHITE);
}
static void paint_notch(void* canvas, int x, int top, int high, int lean) {
    int k = (high - 1) >> 2;
    if (k > LEAN_MOST) k = LEAN_MOST;
    if (lean == 0 || k <= 0) {
        notch_box(canvas, x, top, 2, high);
        return;
    }
    int s = (int)udiv((u32)(high - 1), (u32)(2 * k));
    int y = top;
    for (int j = k; j > 0; --j) {
        notch_box(canvas, x + j * lean, y, 2, s);
        y += s;
    }
    notch_box(canvas, x, y, 2, high - 2 * k * s);
    y += high - 2 * k * s;
    for (int j = 1; j <= k; ++j) {
        notch_box(canvas, x - j * lean, y, 2, s);
        y += s;
    }
}

// The marks of the tracks shown, as notches on their lanes, each leaning the way its own change goes: from the level it
// starts from (from8, derived from the marks before it, so inside an earlier fade it is that fade's level there) to
// its level. Version 7: rows by lane_band, a mark's column inside the tracks' area (stock: 0 to 478). Version 8: every
// track's marks, whichever track is selected.
static void paint_notches(void* canvas, const LevelsTable* live, u32 head) {
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        int top = 0, high = lane_band(m->track, &top);
        if (high <= 0) continue;
        int x = column_of(m->at, head);
        if (x < view.left || x > view.right - 2) continue;
        u32 to8 = (u32)m->level << 8;
        paint_notch(canvas, x, top, high, to8 > (u32)m->from8 ? 1 : to8 < (u32)m->from8 ? -1 : 0);
    }
}

// Step 6 of levels_frame, the picture, only over the stock tape screen: the marks' notches, and the level view of the
// selected track while the TAPE key is held on a track here. Version 11: by what levels_frame kept of this frame in the
// state; called from levels_late when joined to the base's late call, else from levels_frame.
static void picture(const Op1fFrame* now) {
    if (now->bytes < (u32)FRAME_LEVEL_4 || now->canvas == 0 || now->mode != (u32)MODE_TAPE || now->page != 0) return;
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    paint_notches(now->canvas, live, state.paint_head);
    if (state.paint_held && state.paint_here) paint_view(now->canvas, live, state.paint_track, state.paint_head);
}

// Version 11: the late function, joined at the first frame on base 61, called by the base once a frame after every
// pack's frame function (only in a frame in which levels_frame was called), so that what it paints lies over a later
// pack's paint of the whole tape screen. The tape view read again first: what a pack later in the order said in this
// frame counts.
static void levels_late(const Op1fFrame* now) {
    read_view();
    picture(now);
}

// Once a frame, on the display thread.
extern "C" void levels_frame(const Op1fFrame* now) OP1F_NAMED("levels_frame");
extern "C" void levels_frame(const Op1fFrame* now) {
    if (now->bytes < (u32)FRAME_LEVEL_1) return;
    u32 said = 0;
    read_view();                                       // version 7: the tape view of this frame, before any placing
    if (!state.started) {
        state.started = 1;
        if (TAPE_VIEW_NOW != 0) op1f_log(3, LOG_FILE, 1, "levels: ready, version 11, placing by the base's tape view");
        else op1f_log(3, LOG_FILE, 1, "levels: ready, version 11, placing on the stock tape screen");
        // Version 4: the sound through 8 tracks 16's join, asked once (build_r41_levels_sound.cpp); version 10: without
        // 8 tracks through base 56's, which takes the pack's own card, the answer saying which, one line for each answer.
        state.joined = levels_sound_join(&op1f_card_levels);
        if (state.joined == (u32)LEVELS_JOIN_EIGHT) op1f_log(3, LOG_FILE, 9, "levels: joined 8 tracks' track gains");
        else if (state.joined == (u32)LEVELS_JOIN_BASE)
            op1f_log(3, LOG_FILE, 11, "levels: joined the base's tape gains (tracks 1 to 4)");
        else if (state.joined == (u32)LEVELS_JOIN_EIGHT_FULL)
            op1f_log(3, LOG_FILE, 12, "levels: 8 tracks' list of track gains is full: the marks are kept but change no sound");
        else if (state.joined == (u32)LEVELS_JOIN_BASE_FULL)
            op1f_log(3, LOG_FILE, 13, "levels: the base's list of tape gains is full: the marks are kept but change no sound");
        else op1f_log(3, LOG_FILE, 10,
                      "levels: neither 8 tracks 17 nor base 56 is on the unit: the marks are kept but change no sound");
        // Version 11: base 61's late paint call, joined once where its mark is (LATE_JOIN: -1 on an older base, nothing
        // asked, no line), its answer said in one line; joined, the picture is painted from levels_late, not here.
        i32 late = LATE_JOIN(&op1f_card_levels, levels_late);
        state.late = late == 1 ? 1u : 0u;
        if (late == 1) op1f_log(3, LOG_FILE, 14, "levels: joined the base's late paint call: the marks painted after every pack's frame");
        else if (late == 0)
            op1f_log(3, LOG_FILE, 15, "levels: the base's late paint call refused us: the marks painted from the frame function");
        said = 1;
    }

    // 1. The fades follow the tempo (a change of no kept number: nothing noted).
    u32 beat = beat_frames();
    if (beat != levels_tables[levels_live & 1u].beat) {
        LevelsTable* table = other_table();
        levels_derive(table, beat);
        make_live(table);
    }

    // 2. The selected track and the head; the tape playing when the head moved forward from the last frame by
    //    RIDE_CREEP or more and less than RIDE_LEAP, standing when it moved forward by less (the creep after the stop
    //    key) or not at all, a jump when it moved otherwise (a loop's return, a move back, a leap).
    //    Version 10: without 8 tracks only tracks 1 to 4 exist; a track word of 4 to 7 (the stock firmware never sets
    //    one) sets and rides no mark and shows no level view (track_here 0).
    u32 track = TRACK_WORD & 7u;
    u32 track_here = track < 4u || eight_tracks() ? 1u : 0u;
    i32 place = PLACE64;
    u32 head = place < 0 ? 0u : (u32)place >> 6;
    if (head >= FRAMES_MOST) head = 0;
    u32 forward = head > state.last_head ? head - state.last_head : 0u;
    u32 playing = forward >= (u32)RIDE_CREEP && forward < (u32)RIDE_LEAP ? 1u : 0u;
    u32 jumped = head < state.last_head || forward >= (u32)RIDE_LEAP ? 1u : 0u;
    u32 travel = playing ? head - state.last_head : 0u;
    state.last_head = head;

    // 3. The marks kept with the tape: a tape the base told of taken (then the mark in hand is let go), the page's
    //    changes handed over while no hold is on.
    u32 held_now = held;
    if (levels_keep_frame(beat, held_now || state.was_held)) state.have_mark = 0;

    // 4. The knobs while held (and in the frame the key came up, for turns that came just before). The tape playing, a
    //    red turn starts the ride, and while it is on every such frame is the ride's: the grey knob and the red clicks
    //    are taken and let go there. A jump in a ride (a loop's return, reverse, a leap) writes no mark and its turns
    //    are taken and let go too, so none pile up; it takes away the older marks just after the landing place. Marks
    //    just ahead of the head count as passed: up to twice the last playing frame's travel (at most RIDE_LEAP), but
    //    in the frame the key came up only up to the head (the ride ends there). Another track picked, or the head
    //    standing still, ends the ride; then (and with no ride) the hold's mark is shaped as before, at or near the
    //    head. Version 10: on a track not here the knobs are taken and let go, no ride starts and no mark is shaped (a
    //    ride on another track ends, as at any change of track).
    if (held_now || state.was_held) {
        i32 red = take_detents(red_total, &state.red_used);
        i32 grey = take_detents(grey_total, &state.grey_used);
        u32 total = clicks_total;
        u32 clicks = total - state.clicks_used;
        state.clicks_used = total;
        if (state.riding && (track != state.ride_track || (!playing && !jumped))) said |= ride_end();
        if (playing && (state.riding || red != 0)) state.ride_travel = travel;
        u32 ahead = held_now ? state.ride_travel << 1 : 0u;
        if (ahead > (u32)RIDE_LEAP) ahead = (u32)RIDE_LEAP;
        if (state.riding && jumped) {
            said |= ride(track, head, ahead, 0, 1);
            state.ride_travel = 0;                     // a loop's return looks ahead once; reverse play, every frame a
        }                                              // jump, takes nothing more until the tape plays forward again
        else if (track_here && playing && (state.riding || red != 0)) said |= ride(track, head, ahead, red, 0);
        else if (track_here && (red != 0 || grey != 0 || clicks != 0)) said |= shape_mark(track, head, red, grey, clicks);
    }

    // 5. The hold is over (one line a frame at most: when this frame has said one, the end waits for the next; but a
    //    ride ends in the frame the key came up, so that no frame after it takes marks away).
    if (state.was_held && !held_now) {
        if (!said || state.riding) {
            said = end_hold();
            state.was_held = 0;
        }
    } else {
        state.was_held = held_now;
    }

    if (!state.said_blocks && levels_blocks != 0 && !said) {
        state.said_blocks = 1;
        op1f_log(3, LOG_FILE, 2, "levels: the tape calls us");
    }

    // 6. The picture, only over the stock tape screen (picture, above). Version 11: what it paints by kept in the state;
    //    joined to the base's late call, it is painted from levels_late, after every pack's frame function, not here.
    state.paint_head = head;
    state.paint_track = track;
    state.paint_held = held_now;
    state.paint_here = track_here;
    if (!state.late) picture(now);
}
