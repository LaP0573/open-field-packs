// R94 (8 tracks 31): a tape of four tracks and twelve minutes, for the pack that brings a type of it. See build_r94_long_tape.cpp.
// And a tape of two tracks and twenty-four minutes (8 tracks 33, for the pack `mixtape`): in the same tables, and so in the same files. Its
// track t (0 or 1) is four stretches of six minutes, each in a table of its own:
//   0   the firmware's table of track t        1   the one beside it, t + 4, as on a tape of twelve minutes
//   2   t + 6                                  3   the firmware's of track t + 2, the last to be used
// so that up to eighteen minutes the firmware's tables of tracks 3 and 4 stay empty. Those two tracks are not there: read as
// silence, and what is written to them goes nowhere.
#ifndef OP1F_LONG_TAPE_H
#define OP1F_LONG_TAPE_H
enum { TRACK_CHUNKS = 969, LONG_CHUNKS = 1938, PAIR_CHUNKS = 3876, LONG_FRAMES = 31752000, PAIR_FRAMES = 63504000, TAPE_FRAMES_STOCK = 15876000 };
extern "C" volatile unsigned int op1f_long_now asm("op1f_long_now");         // the tape in the store: 1 a long one, 2 one of two tracks
extern "C" volatile unsigned int op1f_long_types asm("op1f_long_types");     // 1: a pack that brings such a type is here, 2: also the other one
static inline int tape_frames() { return op1f_long_now == 2u ? (int)PAIR_FRAMES : op1f_long_now ? (int)LONG_FRAMES : (int)TAPE_FRAMES_STOCK; }
static inline int tape_chunks() { return op1f_long_now == 2u ? (int)PAIR_CHUNKS : op1f_long_now ? (int)LONG_CHUNKS : (int)TRACK_CHUNKS; }
static inline int longest_frames() { return op1f_long_types == 2u ? (int)PAIR_FRAMES : (int)LONG_FRAMES; }
static inline int tape_tracks() { return op1f_long_now == 2u ? 2 : 4; }
// Where a chunk of a long tape is: the table's track (0 to 3 the firmware's, 4 to 7 those beside them) and its place there.
static inline void chunk_home(unsigned track, int chunk, unsigned* table, int* at) {
    unsigned stretch = 0;
    while (chunk >= (int)TRACK_CHUNKS && stretch < 3u) { chunk -= (int)TRACK_CHUNKS; ++stretch; }
    *table = stretch == 0u ? track : stretch == 1u ? track + 4u : stretch == 2u ? track + 6u : track + 2u;
    *at = chunk;
}
// And back: how many chunks stand before the table's first one on its track.
static inline int table_start(unsigned table) {
    if (op1f_long_now == 2u) return table < 2u ? 0 : table < 4u ? 3 * (int)TRACK_CHUNKS : table < 6u ? (int)TRACK_CHUNKS : 2 * (int)TRACK_CHUNKS;
    return op1f_long_now && table >= 4u ? (int)TRACK_CHUNKS : 0;
}
#endif
