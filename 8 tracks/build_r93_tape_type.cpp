// Step R93, the pack 8 tracks (version 30): eight tracks as a type of tape, STUDIO 8-TRACK, in place of a rule for
// every tape. The tape list offers it right behind STUDIO 4-TRACK; a tape of any other type has the original
// firmware's four tracks, its keys and its screens.
//
// The type. The firmware knows four (0 studio, 1 vintage, 2 porta, 3 disk mini) and stops at a number it does not
// know, so a tape of ours keeps the number 0, a studio tape, and carries a member of its own beside it in the tape's
// json, "op1f_8_tracks": 1. Without this pack it is a studio tape whose tracks 5 to 8 wait in their own files.
//
// Which tapes have eight tracks (decide, at the end of every load of a tape's clips):
//   * a tape with the member: what it says, and eight all the same where tracks 5 to 8 hold clips;
//   * a tape without it that holds clips on tracks 5 to 8 (made with a version before 30, whatever its type): eight,
//     and the member is written, so that it stays so once they are erased;
//   * a tape made by the unit without a choice in the list (the base's NEW, and a pack's draft): what the tape before
//     it was, since the base makes it of the type of the tape loaded;
//   * any other: four.
//
// The list. Its type is a number in the list's object (+0x7c). Ours is 5 there and nowhere else: 4 is left to the
// pack `op-1 tape`, which puts a fifth type of the firmware's kind behind the fourth. The order on the knob is
// 0, 5, 1, 2, 3, and 4 where it is there. The firmware's drawing is called with the type 0 for ours, with our title,
// and our parts of the list's picture are shown over the studio machine.
//
// Threads: the decision on the thread that loads tapes (and the start-up), the list on the key thread, the disk mode's
// question on the disk mode's. The word op1f_eight_tracks is read from every thread and written by the decision alone.
// Freestanding: nothing divided, no library.

#include "build_r1_card.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int i32;

#include "build_r94_long_tape.h"
#define FN(type, address) ((type)(address))
#define W(address) (*(volatile u32*)(address))

struct Json { u32 w[4]; };                               // a json value is 12 bytes
struct Text { u32 alloc; union { char in[16]; char* out; }; u32 length, room, more[5]; };   // a string object of the firmware

#define LOG FN(void (*)(int, const char*, int, const char*, ...), 0x8c053a20u)
#define TAPE_DOC() FN(void* (*)(), 0x8d4f2b80u)()
#define TAPE_NOW() FN(int (*)(), 0x8fc219a8u)()
#define DB_SET(key, v) FN(void (*)(int, const char*, void*), 0x8d4f24dcu)(2, (key), (v))
#define JSON_MAKE(j, kind) FN(void (*)(void*, int), 0x8c085ba8u)((j), (kind))
#define JSON_END(j) FN(void (*)(void*), 0x8c0844e0u)(j)
#define JSON_FILE(path, j) FN(int (*)(const char*, void*), 0x8c0534d0u)((path), (j))
#define JSON_WRITE(path, j) FN(int (*)(const Text*, const void*), 0x8c053168u)((path), (j))
#define JSON_HAS(j, k) FN(int (*)(const void*, const char*), 0x8c085068u)((j), (k))
#define JSON_GET(j, k) FN(const void* (*)(const void*, const char*), 0x8c084f74u)((j), (k))
#define JSON_AT(j, k) FN(void* (*)(void*, const char*), 0x8c085e84u)((j), (k))
#define JSON_INT(j) FN(int (*)(const void*), 0x8c084840u)(j)
#define JSON_SIZE(j) FN(int (*)(const void*), 0x8c084c22u)(j)
#define JSON_ITEM(j, n) FN(const void* (*)(const void*, int), 0x8c084ee0u)((j), (n))
#define JSON_SET(to, from) FN(void* (*)(void*, const void*), 0x8c0845b8u)((to), (from))
#define JSON_NUMBER(j, n) FN(void (*)(void*, int), 0x8c083b1cu)((j), (n))
#define TEXT_MAKE(out, s) FN(void (*)(Text*, const char*), 0x8c03e434u)((out), (s))
#define FREE(p) FN(void (*)(void*), 0x8d4e63ccu)(p)
#define STOCK_TYPE_NOW FN(int (*)(), 0x8d4f2bc8u)
#define STOCK_TYPE_AT FN(int (*)(int), 0x8d4f2bf0u)
#define STOCK_FORMAT FN(void (*)(int, int, int), 0x8d4fb720u)
#define FLOAT_OF(i) FN(u32 (*)(i32), 0x04021854u)(i)
#define FLOAT_ADD(a, b) FN(u32 (*)(u32, u32), 0x040218e2u)((a), (b))
#define INT_OF(f) FN(i32 (*)(u32), 0x04020fd8u)(f)
#define LIST_ROWS(list, go) FN(void (*)(void*, int), 0x8c0d719cu)((list), (go))
#define LIST_FILL(list) FN(void (*)(void*), 0x8c0d6e88u)(list)
#define BROWSER() FN(void* (*)(), 0x8fc85340u)()
#define FIND_NODE(screen, id) FN(u8* (*)(void*, const char*, int), 0x8fc25cc0u)((screen), (id), 1)
#define SELECTED_TRACK (*(volatile i32*)0x11905a08u)
#define DRAWN W(0x848da230u)                             // the list's drawing: the type whose machine shows now
#define WANTED W(0x848da234u)                            // and the one it goes to
#define FIFTH_TITLE W(0x848da6c4u)                       // the titles by type: the entry behind the fourth type's
#define NO_FIFTH 0x8fc86950u                             // what it is in the firmware
#define STUDIO_TITLE ((const char*)(0x848da418u - 0x2cu))

enum {
    OURS = 5, FIFTH = 4, STUDIO = 0, STOCK_TRACKS = 4, TAPES = 8,
    KIND_ARRAY = 6, KIND_OBJECT = 7,
    LIST_TYPE = 0x7c, LIST_KNOB = 0x80,                  // the list's object: the type, the knob's place on them as a float
    NODE_DISPLAY = 0x5c,
    BAR = 3072                                           // the bar beside the types, in 1,024ths, from the first to the last
};
static const u32 HALF_FLOAT = 0x3f000000u;
static const char FILE_NAME[] = "../src/db2/op1f_tape_type.cpp";
static const char KEY[] = "op1f_8_tracks", CLIPS[] = "clips", OUR_CLIPS[] = "op1f_clips", CH[] = "ch";
static const char DRAFT[] = "scratch_tape", DRAFT_OF[] = "of";
static const char OUR_TITLE[] = "studio 8-track";

extern "C" {
volatile u32 op1f_eight_tracks OP1F_NAMED("op1f_eight_tracks");     // the loaded tape has eight tracks
extern u32 op1f_cache_made OP1F_NAMED("op1f_cache_made");                  // build_b_cache.cpp: the tracks the cache holds, 8 but for its fallback
volatile u32 op1f_cache_tracks OP1F_NAMED("op1f_cache_tracks") = 8;  // the name other packs ask for how many tracks there are: the loaded tape's
extern volatile u32 op1f_ext_api OP1F_NAMED("op1f_ext_api");          // build_b_storage.cpp: 1, and 0 with a tape of four, for the packs that draw by it
volatile u32 op1f_tape_fresh OP1F_NAMED("op1f_tape_fresh");         // the load under way is of a tape just made
volatile u32 op1f_tape_chosen OP1F_NAMED("op1f_tape_chosen");       // ... by the list, which has said its type
const char* volatile op1f_list_title_text OP1F_NAMED("op1f_list_title_text") = STUDIO_TITLE;
volatile i32 op1f_list_bar_place OP1F_NAMED("op1f_list_bar_place");

void op1f_eight_decide(int from_clips) OP1F_NAMED("op1f_eight_decide");
int op1f_eight_at(int place) OP1F_NAMED("op1f_eight_at");
u32 op1f_list_place(i32 code) OP1F_NAMED("op1f_list_place");
i32 op1f_list_type_at(int place) OP1F_NAMED("op1f_list_type_at");
i32 op1f_list_type_now() OP1F_NAMED("op1f_list_type_now");
void op1f_list_knob(u8* list, u32 delta) OP1F_NAMED("op1f_list_knob");
void op1f_list_format(int place, int code, int empty) OP1F_NAMED("op1f_list_format");
void op1f_list_show(void* screen, int code, int slide) OP1F_NAMED("op1f_list_show");
void op1f_list_show_room(void* screen, int type, int slide) OP1F_NAMED("op1f_list_show_room");
void op1f_list_parts_frame() OP1F_NAMED("op1f_list_parts_frame");
}

static u32 tapes_before;                                 // a tape was loaded since the start
static u32 list_ours;                                    // the list shows ours
static u32 lines = 32;

// ---------------------------------------------------------------------------------------------- the member

static int kind(const void* j) { return ((const u8*)j)[4]; }

static int member(const void* doc) {                     // what the member says, -1 where there is none
    return JSON_HAS(doc, KEY) ? JSON_INT(JSON_GET(doc, KEY)) != 0 : -1;
}
static int has_clip_of_ours(const void* doc, const char* key) {
    if (!JSON_HAS(doc, key)) return 0;
    const void* list = JSON_GET(doc, key);
    if (kind(list) != KIND_ARRAY) return 0;
    for (int i = JSON_SIZE(list) - 1; i >= 0; --i) {
        const void* clip = JSON_ITEM(list, i);
        if (kind(clip) == KIND_OBJECT && JSON_HAS(clip, CH) && JSON_INT(JSON_GET(clip, CH)) >= STOCK_TRACKS) return 1;
    }
    return 0;
}
static int eight_in(const void* doc) {                   // a tape's json alone
    return member(doc) == 1 || has_clip_of_ours(doc, OUR_CLIPS) || has_clip_of_ours(doc, CLIPS);
}
static int draft(const void* doc) {                      // the pack `scratch tape`'s: its tape stands beside the one it is of
    return JSON_HAS(doc, DRAFT) && kind(JSON_GET(doc, DRAFT)) == KIND_OBJECT && JSON_HAS(JSON_GET(doc, DRAFT), DRAFT_OF);
}
static void path_of(char* out, int place) {              // user/tapeNN.json, NN 01 to 08
    static const char P[] = "user/tape00.json";
    for (u32 i = 0; i < sizeof(P); ++i) out[i] = P[i];
    out[10] = (char)('1' + place);
}

// A tape by its place: the loaded one from the decision, another from its file.
int op1f_eight_at(int place) {
    if (place == TAPE_NOW()) return op1f_eight_tracks != 0;
    if ((u32)place >= (u32)TAPES) return 0;
    char path[20];
    Json doc;
    path_of(path, place);
    JSON_MAKE(&doc, 0);
    int eight = JSON_FILE(path, &doc) && kind(&doc) == KIND_OBJECT && eight_in(&doc);
    JSON_END(&doc);
    return eight;
}

// At the end of a load of the tape's clips (op1f_clips_load). from_clips: the tape's own lists held clips of tracks 5
// to 8 that stand on the tape now.
void op1f_eight_decide(int from_clips) {
    const int before = tapes_before && op1f_eight_tracks;
    const int fresh = op1f_tape_fresh != 0, chosen = op1f_tape_chosen != 0;
    op1f_tape_fresh = 0;
    op1f_tape_chosen = 0;
    const void* doc = TAPE_DOC();
    int eight = 0, said = -1;
    if (!op1f_long_now && doc && kind(doc) == KIND_OBJECT) {             // R94: a long tape has four tracks
        said = member(doc);
        eight = said == 1 || from_clips;
        const int follows = said < 0 && !chosen && (fresh || draft(doc));
        if (follows && !eight) eight = before;
        if (eight ? said != 1 : follows) {               // a tape made unasked says four as well: no later load asks again
            Json v;
            JSON_NUMBER(&v, eight);
            DB_SET(KEY, &v);
            JSON_END(&v);
        }
    }
    op1f_eight_tracks = (u32)eight;
    op1f_ext_api = (u32)eight;
    op1f_cache_tracks = eight ? op1f_cache_made : (u32)STOCK_TRACKS;
    tapes_before = 1;
    if (!eight && SELECTED_TRACK >= STOCK_TRACKS) SELECTED_TRACK = STOCK_TRACKS - 1;
    if (lines) {
        --lines;
        LOG(3, FILE_NAME, 1, "tape %d: %d tracks (the tape says %d; clips on 5-8: %d; just made: %d)", TAPE_NOW() + 1, eight ? 8 : 4, said, from_clips, fresh);
    }
}

// ---------------------------------------------------------------------------------------------- the list

static i32 places() { return FIFTH_TITLE != NO_FIFTH ? 6 : 5; }
static i32 place_of(i32 code) { return code == STUDIO ? 0 : code == OURS ? 1 : code + 1; }
static i32 code_at(i32 place) { return place == 0 ? (i32)STUDIO : place == 1 ? (i32)OURS : place - 1; }

u32 op1f_list_place(i32 code) { return FLOAT_OF(place_of(code)); }

i32 op1f_list_type_now() {
    i32 type = STOCK_TYPE_NOW();
    return type == STUDIO && op1f_eight_tracks ? (i32)OURS : type;
}
i32 op1f_list_type_at(int place) {
    i32 type = STOCK_TYPE_AT(place);
    return type == STUDIO && op1f_eight_at(place) ? (i32)OURS : type;
}

static i32 order(u32 f) { return f & 0x80000000u ? -(i32)(f & 0x7fffffffu) : (i32)f; }   // floats in the order of ints

// The type knob, in place of the firmware's: the same steps with our number of types and our order.
void op1f_list_knob(u8* list, u32 delta) {
    volatile u32* at = (volatile u32*)(list + LIST_KNOB);
    const i32 old = INT_OF(*at);
    const u32 top = FLOAT_ADD(FLOAT_OF(places() - 1), HALF_FLOAT);
    u32 now = FLOAT_ADD(*at, delta);
    if (order(now) < order(HALF_FLOAT)) now = HALF_FLOAT;
    if (order(now) > order(top)) now = top;
    *at = now;
    i32 place = INT_OF(now);
    if (place == old) return;
    place = place > old ? old + 1 : old - 1;             // one type at a time, however fast the turn: none is passed unseen
    *(volatile i32*)(list + LIST_TYPE) = code_at(place);
    LIST_ROWS(list, 1);
    LIST_FILL(list);
    FN(void (*)(void*, int, int), 0x8fc868ccu)(BROWSER(), *(volatile i32*)(list + LIST_TYPE), 1);
}

// The drawing of a type: ours is the studio's with our title. The firmware slides the machines from one type to another;
// between the studio's and ours the machine stays and its meters change.
void op1f_list_show(void* screen, int code, int slide) {
    const u32 ours = code == OURS;
    const int type = ours ? (int)STUDIO : code;
    list_ours = ours;
    op1f_list_title_text = ours ? OUR_TITLE : STUDIO_TITLE;
    op1f_list_bar_place = place_of(code) * (places() == 6 ? (i32)((BAR + 2) / 5) : (i32)(BAR / 4));
    op1f_list_show_room(screen, type, slide);
}

// Once a frame: our parts of the picture. They lie on the studio machine: on the way to another type they stay until it is gone.
void op1f_list_parts_frame() {
    static void* seen;
    static u8* nodes[3];
    static u32 shown;
    static const char* const IDS[3] = { "op1f_l8_deck", "op1f_l8_pill", "op1f_l4_pill" };
    u8* screen = (u8*)BROWSER();
    void* picture = screen ? *(void* volatile*)(screen + 4) : 0;
    if (!picture) return;
    if (picture != seen) {
        seen = picture;
        for (int i = 0; i < 3; ++i) nodes[i] = FIND_NODE(screen, IDS[i]);
    }
    if (WANTED == (u32)STUDIO || DRAWN == WANTED) shown = list_ours;
    for (int i = 0; i < 3; ++i) if (nodes[i]) nodes[i][NODE_DISPLAY] = (u8)(i == 2 ? !shown : shown);
}

// NEW in the list: a studio tape, and the member written into its file before the list loads it.
void op1f_list_format(int place, int code, int empty) {
    op1f_tape_chosen = 1;
    STOCK_FORMAT(place, code == OURS ? (int)STUDIO : code, empty);
    if (code != OURS || (u32)place >= (u32)TAPES) return;
    char path[20];
    Json doc;
    int written = 0;
    path_of(path, place);
    JSON_MAKE(&doc, 0);
    if (JSON_FILE(path, &doc) && kind(&doc) == KIND_OBJECT) {
        Json v;
        JSON_NUMBER(&v, 1);
        JSON_SET(JSON_AT(&doc, KEY), &v);
        JSON_END(&v);
        Text t;
        for (u32 i = 0; i < sizeof(t) / 4u; ++i) ((volatile u32*)&t)[i] = 0;
        TEXT_MAKE(&t, path);
        written = JSON_WRITE(&t, &doc);
        if (t.room >= 16u) FREE(t.out);
    }
    JSON_END(&doc);
    if (!written) LOG(1, FILE_NAME, 2, "tape %d: %s could not be written: it has 4 tracks", place + 1, path);
}
