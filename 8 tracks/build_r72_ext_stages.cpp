// Made for OS 1.7.3; every address the code uses is 1.7.3's.
// Step R72, the pack 8 tracks: a stage for each tape track, from any number of packs at once, the way
// op1f_track_gain_join (build_r44_track_gains.cpp) takes the tracks' levels.
//
// What a pack does to use it (the whole contract; nothing here is fitted to one pack):
//   * It declares the name op1f_ext_stage_join weak, so that it still loads where 8 tracks does not run (the name is
//     0 there), and calls it through that name once, with a function of its own: from its frame function (the display
//     thread) is the usual place; any thread but the audio thread will do. op1f_ext_stage_join(fn) answers 1 when fn
//     is on the list (joined now, or already), 0 when fn is 0 or the list is full (JOINS functions). There is no
//     leave: a pack with nothing to do returns at once.
//   * 8 tracks calls fn(shares) on the audio thread once every block of 64 samples, inside the tape mixer's call
//     (op1f_mixer_ext, build_b_play.cpp), after it has made tracks 5 to 8 and before it adds them into the sums. That
//     call only runs while the tape moves: with the tape stopped, no stage runs.
//       - shares is op1f_ext_share itself: tracks 5 to 8, 128 words each (64 left, then 64 right, Q31), each track's
//         share after its strip and the tape level; zeros for a track that added nothing. fn changes them in place.
//       - The tape's sums hold tracks 1 to 4 only, and tracks 1 to 4 still stand in the firmware's own per-track
//         buffers, after their strip and the tape level. fn may change those too; then it adds what it changed into
//         the sums itself.
//     Every joined function is called in turn, in the order they joined, on the same shares: each one gets what the
//     one before it left. 8 tracks then adds the four shares into the sums, track 5 first. So op1f_ext_share stays
//     exactly what went into the sums, the stages included, and a track whose stage still sounds (an echo's tail
//     after the track went quiet) counts as adding that block: its op1f_ext_share_at moves on.
//   * In fn the audio thread's rules hold: no line logged, no float, no / or % but by powers of two, no 64-bit
//     arithmetic, no call of the base, of the firmware or of a runtime, no wait. Its cycles are the tape mixer's: the
//     loader does not count them. It keeps no pointer to shares past its return.
//   * With no function joined, 8 tracks adds tracks 5 to 8 as 21 does, bit for bit.
//
// The list: a joiner writes the function first and the count after, one word each, inside op1f_mask's section (so two
// joiners on two threads cannot take the same place); the audio thread reads the count once a block, then the
// functions below it, so it never sees a place not yet written. Nothing is ever taken off the list.
//
// Threads: op1f_ext_stage_join on any thread but the audio thread; op1f_ext_stages_block on the audio thread, from
// op1f_mixer_ext. Freestanding: nothing is divided, nothing of a runtime is called.

typedef unsigned int u32;
typedef int i32;

#ifndef OP1F_NAMED
#ifdef OP1F_HOST
#define OP1F_NAMED(x)
#else
#define OP1F_NAMED(x) asm(x)
#endif
#endif

enum {
    JOINS = 8                   // how many functions may join
};

typedef void (*ExtStageFn)(i32* shares);

#ifdef OP1F_HOST
extern "C" unsigned mock_mask();
extern "C" void mock_unmask(unsigned was);
#define MASK mock_mask
#define UNMASK mock_unmask
#else
extern "C" unsigned op1f_mask() OP1F_NAMED("op1f_mask");  // the base's (level 3): interrupts held, the earlier state answered
extern "C" void op1f_unmask(unsigned was) OP1F_NAMED("op1f_unmask");
#define MASK op1f_mask
#define UNMASK op1f_unmask
#endif

static ExtStageFn volatile joined[JOINS];                 // the joined functions, in the order they joined
extern "C" volatile u32 op1f_ext_stage_joins OP1F_NAMED("op1f_ext_stage_joins");     // how many: written after the function
volatile u32 op1f_ext_stage_joins;
extern "C" u32 op1f_ext_stage_refused OP1F_NAMED("op1f_ext_stage_refused");          // joins answered 0 (a full list, or no function)
u32 op1f_ext_stage_refused;
extern "C" u32 op1f_ext_stage_blocks OP1F_NAMED("op1f_ext_stage_blocks");            // blocks in which the joined functions ran (audio thread)
u32 op1f_ext_stage_blocks;

// A pack's function joins the list (any thread but the audio thread). 1: on the list; 0: none given, or the list full.
extern "C" int op1f_ext_stage_join(ExtStageFn fn) OP1F_NAMED("op1f_ext_stage_join");
extern "C" int op1f_ext_stage_join(ExtStageFn fn) {
    int answer = 0;
    unsigned was = MASK();
    if (fn) {
        u32 count = op1f_ext_stage_joins;
        answer = 1;
        u32 k = 0;
        while (k < count && joined[k] != fn) ++k;
        if (k == count) {                                  // a new one: the function first, then the count
            if (count < (u32)JOINS) {
                joined[count] = fn;
                op1f_ext_stage_joins = count + 1;
            } else {
                answer = 0;
            }
        }
    }
    if (!answer) ++op1f_ext_stage_refused;
    UNMASK(was);
    return answer;
}

// Audio thread, each block, from op1f_mixer_ext: the first count joined functions, in the order they joined, on the
// shares. count is the number op1f_mixer_ext read at the start of its call (the functions below it are written).
extern "C" void op1f_ext_stages_block(u32 count, i32* shares) OP1F_NAMED("op1f_ext_stages_block");
extern "C" void op1f_ext_stages_block(u32 count, i32* shares) {
    for (u32 k = 0; k < count; ++k) joined[k](shares);
    ++op1f_ext_stage_blocks;
}
