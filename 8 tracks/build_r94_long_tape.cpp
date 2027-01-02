// R94 (8 tracks 31): a tape of four tracks and twelve minutes.
//
// The unit's block map has 969 chunks a track, six minutes. Tracks 5 to 8 have as many of their own beside it
// (build_b_storage.cpp), and on a tape of four tracks they are empty. A long tape keeps the second half of track t there,
// as track t + 4: chunk c from 969 on is chunk c - 969 of track t + 4. The reads, the writes and the unmapping of a chunk
// pass through this pack already, so they are split here, and the store, its file, the undo records, the copy and the
// sums need nothing new.
//
// Which tape is long is not said here: a pack that brings the type calls op1f_tape_long(1) before the tape's store is
// opened (and 0 for any other), and gives the firmware its length. Without such a pack nothing here is ever on.
//
// The firmware without packs must still start with such a tape loaded: it stops on a head, a loop or a clip past six
// minutes. So the tape's file holds what the firmware reads, kept inside six minutes, and ours beside it:
//   pos, loop_in, loop_out  held to six minutes; the true ones in op1f_pos, op1f_loop_in, op1f_loop_out, used again only
//                           while the firmware's still stand at the bound
//   clips                   those that end within six minutes; the others in op1f_late_clips (build_k_clips.cpp)
//
// The cache finds a slot by its chunk in a table of 969: op1f_slots has 3,876 and takes its place for every tape. The
// firmware's table is kept as it was for the first six minutes, for the packs that read it.
#include "build_r94_long_tape.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;
#define FN(type, address) ((type)(address))
#define LRU_OUT FN(void (*)(void*), 0x8fc212d2u)              // a slot taken out of the list
#define LRU_HEAD_IN FN(void (*)(void*), 0x8fc212b2u)          // and put at its head
#define LRU_TAIL_OUT FN(void* (*)(), 0x8fc21328u)             // the last of the list, taken out
#define TAPE_DOC FN(void* (*)(), 0x8d4f2b80u)
#define DB_SET FN(void (*)(int, const char*, void*), 0x8d4f24dcu)
#define JSON_NUMBER FN(void (*)(void*, int), 0x8c083b1cu)
#define JSON_END FN(void (*)(void*), 0x8c0844e0u)
#define JSON_HAS FN(int (*)(const void*, const char*), 0x8c085068u)
#define JSON_GET FN(const void* (*)(const void*, const char*), 0x8c084f74u)
#define JSON_INT FN(int (*)(const void*), 0x8c084840u)
#define LOOP_IN FN(i32 (*)(), 0x8f01e450u)
#define LOOP_OUT FN(i32 (*)(), 0x8f0206b4u)
#define HEAD (*(volatile u32*)0x11905a18u)                    // in 64ths of a frame

struct Slot { u8 valid, stale, write_pending, pad; u16 dirty_tracks; short logical_chunk; u16 index, pad2; i32 frame_pos; u8* data; Slot *next, *prev; };
struct Json { u32 w[4]; };
struct Lift { u32 w0, w4; const i32 *begin, *end; u32 room; i32 start, stop; };

extern "C" {
Slot* volatile op1f_slots[PAIR_CHUNKS] asm("op1f_slots");
volatile u32 op1f_long_now asm("op1f_long_now");
volatile u32 op1f_long_types asm("op1f_long_types");
volatile u32 op1f_tape_long_1 asm("op1f_tape_long_1") = 1;    // the word a pack looks for
volatile u32 op1f_tape_pair_1 asm("op1f_tape_pair_1") = 1;    // and the one for a tape of two tracks: 3 and 4 below
void op1f_tape_long(int on) asm("op1f_tape_long");
Slot* op1f_slot_of(i32 logical) asm("op1f_slot_of");
void op1f_slot_wanted(i32 logical) asm("op1f_slot_wanted");
i32 op1f_long_io_read(u32 track, u32 offset, u32 length, u8* to) asm("op1f_long_io_read");
i32 op1f_long_io_write(u32 track, u32 offset, u32 length, const u8* from) asm("op1f_long_io_write");
i32 op1f_stock_io_read(u32, u32, u32, u8*) asm("op1f_stock_io_read");           // build_b_record.s: the firmware's own, by their rooms
i32 op1f_stock_io_write(u32, u32, u32, const u8*) asm("op1f_stock_io_write");
i32 op1f_ext_io_read(u32, u32, u32, u8*) asm("op1f_ext_io_read");               // build_b_storage.cpp
i32 op1f_ext_io_write(u32, u32, u32, const u8*) asm("op1f_ext_io_write");
int op1f_long_lift(Lift* lift) asm("op1f_long_lift");
i32 op1f_long_save_in() asm("op1f_long_save_in");
i32 op1f_long_save_out() asm("op1f_long_save_out");
i32 op1f_long_save_head() asm("op1f_long_save_head");
i32 op1f_long_number(const void* doc, const char* key) asm("op1f_long_number");
}

// on: 1 the tape about to be opened is long, 0 it is not, 2 such a type is here (once, before any tape is opened); 3 the tape is
// one of two tracks, 4 that type is here.
void op1f_tape_long(int on) {
    if (on == 2 || on == 4) { if (op1f_long_types < (u32)on / 2u) op1f_long_types = (u32)on / 2u; }
    else op1f_long_now = on == 1 ? 1u : on == 3 ? 2u : 0u;
}

static void slot_set(i32 logical, Slot* slot) {
    op1f_slots[logical] = slot;
    if (logical < (i32)TRACK_CHUNKS) ((Slot* volatile*)0x848ced60u)[logical] = slot;
}
Slot* op1f_slot_of(i32 logical) { return (u32)logical < (u32)PAIR_CHUNKS ? op1f_slots[logical] : 0; }
// The firmware's 0x8fc2149a over our table: the chunk's slot to the head of the list, or the last one given to it.
void op1f_slot_wanted(i32 logical) {
    if (logical < 0 || logical >= tape_chunks()) return;
    Slot* slot = op1f_slots[logical];
    if (slot) LRU_OUT(slot);
    else {
        slot = (Slot*)LRU_TAIL_OUT();
        if (slot->logical_chunk >= 0) slot_set(slot->logical_chunk, 0);
        volatile Slot* s = slot;                              // in the firmware's order: another thread reads them
        s->logical_chunk = (short)logical;
        s->frame_pos = logical << 14;
        s->valid = 0;
        s->stale = 0;
        s->write_pending = 0;
        s->dirty_tracks = 0;
        slot_set(logical, slot);
    }
    LRU_HEAD_IN(slot);
}

// A range of a long tape's track, in the pieces that its tables make of it (the stub asked: one that ends past the first
// table, or on a tape of two tracks one of a track it has not).
static const u32 HALF = (u32)TRACK_CHUNKS << 17;
#define ROM_FILL FN(void* (*)(void*, int, u32), 0x04022ea8u)
static i32 long_io(u32 track, u32 offset, u32 length, u8* buffer, int write) {
    if (track >= (u32)tape_tracks()) {
        if (!write) ROM_FILL(buffer, 0, length);
        return (i32)length;
    }
    u32 done = 0;
    while (done < length) {
        u32 table, at = offset + done, before = 0;
        i32 chunk;
        if ((at >> 17) >= (u32)tape_chunks()) break;
        chunk_home(track, (i32)(at >> 17), &table, &chunk);
        before = ((u32)chunk << 17) + (at & 0x1ffffu);               // in the table's own bytes
        u32 n = HALF - before;
        if (n > length - done) n = length - done;
        i32 got = table < 4u ? (write ? op1f_stock_io_write(table, before, n, buffer + done) : op1f_stock_io_read(table, before, n, buffer + done))
                             : (write ? op1f_ext_io_write(table, before, n, buffer + done) : op1f_ext_io_read(table, before, n, buffer + done));
        if (got < 0) return got;
        done += (u32)got;
        if (got != (i32)n) break;
    }
    return (i32)done;
}
i32 op1f_long_io_read(u32 track, u32 offset, u32 length, u8* to) { return long_io(track, offset, length, to, 0); }
i32 op1f_long_io_write(u32 track, u32 offset, u32 length, const u8* from) { return long_io(track, offset, length, (u8*)from, 1); }

// A lift, of one track or of all: the clipboard's files hold six minutes and a third a track, so it takes six at most.
int op1f_long_lift(Lift* lift) {
    if (!op1f_long_now || lift->stop - lift->start <= (i32)TAPE_FRAMES_STOCK) return 0;
    lift->stop = lift->start + (i32)TAPE_FRAMES_STOCK;
    return 1;
}

// ---------------------------------------------------------------- the head and the loop, in the tape's file
static const char OUR_POS[] = "op1f_pos", OUR_IN[] = "op1f_loop_in", OUR_OUT[] = "op1f_loop_out";
enum { IN_BOUND = TAPE_FRAMES_STOCK - 44100 };                // a loop past six minutes: the last second of them
static i32 kept(const char* ours, i32 value, i32 bound) {
    if (!op1f_long_now) return value;
    Json v;
    JSON_NUMBER(&v, value);
    DB_SET(2, ours, &v);
    JSON_END(&v);
    return value > bound ? bound : value;
}
i32 op1f_long_save_in() { return kept(OUR_IN, LOOP_IN(), IN_BOUND); }
i32 op1f_long_save_out() { return kept(OUR_OUT, LOOP_OUT(), TAPE_FRAMES_STOCK); }
i32 op1f_long_save_head() { return kept(OUR_POS, (i32)(HEAD >> 6), TAPE_FRAMES_STOCK); }
// The firmware's three reads: a member of the tape's document as a number.
i32 op1f_long_number(const void* doc, const char* key) {
    i32 value = JSON_INT(JSON_GET(doc, key));
    const int is_pos = key[0] == 'p', is_in = key[5] == 'i';   // pos, loop_in, loop_out
    const char* ours = is_pos ? OUR_POS : is_in ? OUR_IN : OUR_OUT;
    const i32 bound = is_in && !is_pos ? (i32)IN_BOUND : (i32)TAPE_FRAMES_STOCK;
    if (!op1f_long_now) return value;
    if (value == bound && JSON_HAS(doc, ours)) {
        i32 mine = JSON_INT(JSON_GET(doc, ours));
        if (mine > bound && mine <= tape_frames()) return mine;
    }
    return value;
}

// The unmapping of a chunk of a long tape.
extern "C" void op1f_stock_unmap(u32 track, i32 chunk) asm("op1f_stock_unmap");      // build_d_mtp.s: the firmware's own
extern "C" void op1f_ext_unmap_chunk(u32 track, u32 logical) asm("op1f_ext_unmap_chunk");
extern "C" void op1f_long_unmap(u32 track, i32 chunk) asm("op1f_long_unmap");
extern "C" void op1f_long_unmap(u32 track, i32 chunk) {
    if (track >= (u32)tape_tracks() || chunk < 0 || chunk >= tape_chunks()) return;
    u32 table;
    chunk_home(track, chunk, &table, &chunk);
    if (table < 4u) op1f_stock_unmap(table, chunk);
    else op1f_ext_unmap_chunk(table, (u32)chunk);
}
