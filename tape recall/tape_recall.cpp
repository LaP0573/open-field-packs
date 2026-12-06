// The pack `tape recall`, version 5, for OS 1.7.3 under the base whose mark is op1f_sounds_2: two parts behind one card
// (tape_recall_card.s, written from recipe.json by tools/pack_build.py card):
//   save_mod.cpp     save mod 4 by Reverdy-Carrasco (MIT, its notice at its top), adopted on 2026-12-06: the mixer's
//                    pages 2 to 4, the master effect, M1 and M2 and the tape's speed, kept with each tape as the member
//                    save_mod
//   tape_sounds.cpp  tape sounds 2: each tape's sixteen synth and drum sounds while PER TAPE is on, the tape's id kept
//                    as the member tape_sounds, the other tapes' sets in the hidden folder "tape sounds"
// The card's one keeps ask lists both keys (the base takes one keeps ask a card). The three sources are compiled each
// on its own, since the parts' helpers share names; they meet through the four functions below and the card.

#include "build_r6e_card.h"

extern "C" void save_mod_part_frame(const Op1fFrame* now) OP1F_NAMED("save_mod_part_frame");
extern "C" void save_mod_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("save_mod_part_changed");
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) OP1F_NAMED("tape_sounds_part_frame");
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_sounds_part_changed");

enum { FRAME_BYTES_LEAST = 36 };    // under it both parts return (save mod wants 40 bytes, tape sounds 36)

// The card's frame function: nothing when neither part has anything to do, then save mod's part, then tape sounds'.
extern "C" void tape_recall_frame(const Op1fFrame* now) OP1F_NAMED("tape_recall_frame");
extern "C" void tape_recall_frame(const Op1fFrame* now) {
    if (!now || now->bytes < (unsigned)FRAME_BYTES_LEAST) return;
    save_mod_part_frame(now);
    tape_sounds_part_frame(now);
}

// The keeps ask's `changed`: told to both parts, each taking what is its own.
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_recall_changed");
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) {
    save_mod_part_changed(where, which, how);
    tape_sounds_part_changed(where, which, how);
}
