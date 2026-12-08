// The pack tape automation (`levels` until version 8): a level for each tape track along the tape. What its three
// units share. A mark says: on this track, from this place on, the level goes to N, and the change takes this long.
// A track with no mark plays as it always did.
//
//   build_r41_levels_marks.cpp   the marks themselves: plain C++, nothing of the firmware or the base, so it runs on
//                                the PC too (for tests this tree does not hold)
//   build_r41_levels_sound.cpp   the audio thread: each block, a gain for each track from the tape's place; version 4
//                                hands it to 8 tracks 16's join (op1f_track_gain_join), beside sidechain;
//                                version 10, without 8 tracks, to base 56's (op1f_tape_gain_join)
//   build_r41_levels_page.cpp    the display thread: the knobs with the tape key held, the picture, the log lines
//   build_r41_levels_keep.cpp    version 2: the display thread's keeping of the marks in the tape's own
//                                file, through the base's level 7 (open-field's docs/level-7.md)
//   build_r41_levels_digits.cpp  version 3: the big level number in thin digits of our own, the size and
//                                weight of the stock mixer's, drawn with the base's op1f_paint_line
//
// Rules of every unit here (the card build.md): no `/` and no `%` but by a power of two, no 64-bit multiply or
// divide, no floats (nothing of a runtime is linked); nothing is logged from the audio thread.
//
// Two tables, one writer: the display thread changes the table the audio thread does not read, then writes
// levels_live (one word). The audio thread reads levels_live once a block and is never interrupted by the display
// thread, so it sees a whole table every time.
#ifndef BUILD_R41_LEVELS_H
#define BUILD_R41_LEVELS_H

#define LEVELS_TRACKS 8
#define LEVELS_MARKS 128            // the marks one tape holds, all its tracks together
#define LEVELS_FULL 99              // a level: 0 is silence, 99 the track's own level in the mixer (never above it)
#define LEVELS_TICK 512u            // a mark stands on a multiple of this many frames (11.6 ms at 44,100 Hz)
#define LEVELS_TICKS 32768u         // ticks a mark's place may take (15 bits; the tape has 31,008)
#define LEVELS_STEPS 10             // fade steps: 0 a cut (LEVELS_TICK frames, no click), then 1, 2, 4, 8, 16, 32, 64,
                                    // 128, 256 quarter beats (a quarter beat to 64 beats)
#define LEVELS_FORMAT 1             // the first whole number of levels_values

typedef struct LevelsMark {
    unsigned int at;                // frames from the tape's start, a multiple of LEVELS_TICK
    unsigned int fade;              // derived: the frames the change takes, never under LEVELS_TICK
    unsigned short from8;           // derived: the level the change starts from, x 256
    unsigned char track;            // 0 to 7
    unsigned char level;            // 0 to 99: where the change ends
    unsigned char step;             // the fade step, 0 to LEVELS_STEPS - 1
    unsigned char spare[3];
} LevelsMark;

typedef struct LevelsTable {
    unsigned int count;
    unsigned int beat;              // frames a beat, as fade and from8 were derived with
    LevelsMark marks[LEVELS_MARKS]; // sorted by track, then by at; no two of a track on one tick
} LevelsTable;

#ifdef __cplusplus
extern "C" {
#endif

// --- build_r41_levels_marks.cpp: no state of its own, every function works on the table it is given ---

void levels_clear(LevelsTable* table, unsigned int beat);
// fade and from8 of every mark again, for a beat of this many frames (after any change, and when the tempo changes).
// A mark that begins while the one before it is still changing starts from the level reached by then: no jump.
void levels_derive(LevelsTable* table, unsigned int beat);
// The mark of this track nearest to the frame and no further than `reach` frames from it; its index, or -1.
int levels_find(const LevelsTable* table, int track, unsigned int frame, unsigned int reach);
// A new mark, sorted in, the frame rounded to its tick; its index. -1 when the table is full, the track or the frame
// is out of range, or the track has a mark on that tick already. Derives.
int levels_put(LevelsTable* table, int track, unsigned int frame, int level, int step);
// A mark's level and step changed, each held to its range. Derives.
void levels_set(LevelsTable* table, int index, int level, int step);
// A mark taken out. Derives.
void levels_drop(LevelsTable* table, int index);
// Version 12 (step R72): every mark of a track taken out, the others kept in their order; answers how many were taken
// (0 for a track with none, or out of range). Derives.
unsigned int levels_drop_track(LevelsTable* table, int track);
// 1 when the mark changes nothing: it ends at the level it starts from.
int levels_idle(const LevelsTable* table, int index);
// The track's level x 256 at a frame (0 to 99 x 256); 99 x 256 for a track with no mark, and before its first one.
unsigned int levels_level8(const LevelsTable* table, int track, unsigned int frame);
// Version 4, for the audio thread: levels_level8's answer, the same for every table kept sorted as above, found by a
// binary search (at most 8 turns for 128 marks, two looks for a track before the first mark's or after the last's) and
// a 16-turn divide inside a fade, where levels_level8 reads every mark and divides in 32.
unsigned int levels_level8_fast(const LevelsTable* table, int track, unsigned int frame);
// A level x 256 as a gain in Q31, a square law (half the level is a quarter of the gain, -12 dB); 99 x 256 and above
// gives 0x7fffffff exactly, 0 gives 0.
int levels_gain(unsigned int level8);
// The marks as whole numbers for the tape's file: out[0] = LEVELS_FORMAT, then one number a mark,
// tick | level << 15 | step << 22 | track << 26. Returns how many numbers were written (at most `most`).
int levels_values(const LevelsTable* table, int* out, int most);
// The table from such numbers, in any order: a number out of range or a second mark of a track on one tick is
// dropped, an unknown format drops all. Sorts, derives.
void levels_take(LevelsTable* table, const int* in, int count, unsigned int beat);
// Version 2: the numbers as the JSON text the tape keeps under LEVELS_KEY, levels_values's in a list,
// "[1,n,n,...]", ended by a zero. Answers its length (at most LEVELS_TEXT_MOST), or -1 when `room` (with the zero) is
// too small, and then out holds an empty text.
int levels_text(const LevelsTable* table, char* out, int room);
// The table from such a text, of at most `length` bytes (it may end sooner, at a zero). A JSON list of whole numbers
// and nothing else (blanks allowed around them) is taken as levels_take takes its numbers: a number out of range is
// dropped, the others kept, at most LEVELS_MARKS marks. Anything else gives an empty table, derived: a text that is
// not such a list (a fraction, an exponent, a word, a nested list, a number past 32 bits, an empty list, a text cut
// short) answers LEVELS_READ_DAMAGED, a list whose first number is not LEVELS_FORMAT answers LEVELS_READ_OTHER.
// Otherwise answers how many marks were taken. Reads no byte past `length`.
int levels_read(LevelsTable* table, const char* text, int length, unsigned int beat);

#define LEVELS_KEY "levels_marks"        // the member of the tape's file (the recipe's keeps ask)
#define LEVELS_TEXT_MOST 1283            // the longest text: "[1," and 128 numbers of at most 9 digits, commas, "]"
#define LEVELS_READ_DAMAGED (-1)
#define LEVELS_READ_OTHER (-2)

// --- build_r41_levels_keep.cpp (version 2): the marks kept in the tape's own file, on the display thread ---

// The card's `changed` (its keeps ask): notes what the base says of the tape in single words, calls nothing.
void levels_changed(unsigned int where, unsigned int which, unsigned int how);
// Once a frame, from levels_frame, before the knobs are read. First a tape the base told of (loaded at the start,
// switched to, made new or copied) is taken: its marks read into the table the audio thread does not read, which is
// then made live. A load hands nothing over: a tape the base answers "no file" for starts empty, and so does one whose
// member could not be read (damaged, another format). The base answers "no file" also for a member it did not take
// (a fraction, a number past 32 bits, the tape's room for pack values full: its take_from), so an empty list handed
// over there would write over the marks kept there at the next save. Such a member stays in the file as
// it is until a mark is changed on that tape. While the base answers "not now" the load waits for the next frame.
// Then, while `holding` is 0, marks changed since they were last handed over (levels_keep_note) are handed to the
// base, which writes them at the unit's next save of the tape; not when they are the same as the tape's, as taken at
// its load or last handed over (a mark put and dropped in one hold writes nothing). Answers 1 when the live table was replaced (a tape's,
// or an empty one once the keeping is off), else 0.
unsigned int levels_keep_frame(unsigned int beat, unsigned int holding);
// The page changed the marks (a mark put, set or dropped): they are handed over at the first frame with no hold.
void levels_keep_note(void);

// --- build_r41_levels_digits.cpp (version 3): the display thread, from the frame function only ---

// Once, before the first number (levels_paint_number calls it itself when it was not): finds each digit's strokes.
void levels_digits_ready(void);
// The number n (held to 0 to 99) in two digits as the stock mixer shows its levels (8 is "08"): thin lines, a pen 2
// pixels wide, each digit 42 pixels wide and 52 tall (a 1 is 2 wide), 6 pixels between them; the ink's top-left at
// (x, y), so "99" covers x to x + 89 and y to y + 51. With the frame's canvas.
void levels_paint_number(void* canvas, int x, int y, unsigned int n, unsigned int colour);

// --- build_r41_levels_sound.cpp: what the audio thread and the display thread share ---

extern LevelsTable levels_tables[2];
extern volatile unsigned int levels_live;                   // 0 or 1: the table the audio thread reads
extern volatile unsigned int levels_blocks;                 // blocks handled since the start (wraps)
extern volatile int levels_gain_now[LEVELS_TRACKS];         // the gain last given to each track, Q31
extern volatile unsigned int levels_frame_now;              // the tape's place at that block, frames

// Version 4, the display thread, once (levels_frame's first frame): the unit's block function joined to 8
// tracks' list of the tracks' gains (8 tracks 16 or later). Version 10: to 8 tracks' list where its name
// op1f_track_gain_join is offered (all eight tracks, as version 9), else, where base 56's mark op1f_tape_gain_1 is
// offered, to the base's op1f_tape_gain_join (tracks 1 to 4), which takes the pack's own card first and then the
// function: the page hands its own card (op1f_card_levels) as `card`, used for the base's join alone (8 tracks' takes
// the function only); never both: 8 tracks' offered but full, the base's is not tried. Answers which, one of
// LEVELS_JOIN_*; not joined, the marks are kept but change no sound. 8 tracks is on the unit (tracks 5 to 8 exist) for
// LEVELS_JOIN_EIGHT and LEVELS_JOIN_EIGHT_FULL alone.
#define LEVELS_JOIN_NONE 0                // neither name offered: no 8 tracks 16 or later and base 55 or older
#define LEVELS_JOIN_EIGHT 1               // joined 8 tracks' (version 9's 1)
#define LEVELS_JOIN_BASE 2                // no 8 tracks; joined the base's
#define LEVELS_JOIN_EIGHT_FULL 3          // 8 tracks' offered, its list full: not joined
#define LEVELS_JOIN_BASE_FULL 4           // no 8 tracks, the base's offered, its list full: not joined
unsigned int levels_sound_join(const void* card);

#ifdef __cplusplus
}
#endif

#endif
