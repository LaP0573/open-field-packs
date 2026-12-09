// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// 2026-12-09: fx train 30: the train page's light look, the setting "light visuals" of the pack's row under
// settings > PACKS (the card's options ask, option 0, a switch that starts off). Off, nothing here is drawn and the page
// is fx train 29's (fx train/build_r6b_train.cpp). On, the page is the outside contributor's (their TRAIN v24, internal
// version 46, forked from the published fx train 28): four live waveforms on one
// line, one per wagon in train order, each wagon's effect named under its stretch in its knob's colour, a dim waveform
// and a red "cpu limit" for a pick over the ceiling, "master" on the master's train, the autogain's panel while T3 is
// held and a knob turns, the cost bar under shift. Their drawing is taken as they wrote it (their build_r6b_train.cpp's
// build_screen, wave_y, label, gain_text and dress), on a document of its own made from their picture, served as
// fxlight.svg (fx train/pictures/fxlight.svg.make), at the first frame the switch is on; until then it takes none of the heap.
// The keys, the knobs, the sound and the saved files are the same in both looks: build_r6b_train.cpp still reads the
// chain's view, and gives the base this document as the layer's page (op1f_page_stand_in, ask 2), or the master's page
// over the mixer, while the switch is on, its own when it is off again (the next frame: no restart).
// The waveforms come from the chain's tap (fx train/build_r6c_chain.cpp, op1f_p62_tap): set to the host's number plus one
// while this page dresses that host's train, 0 otherwise, so the audio thread does nothing more while the look is off
// or its page is not up. The switch is read with op1f_option, an optional name (a base before 32: off).
// From the display thread only (r6b's op1f_train_frame), but op1f_p62_light_doc (any thread: one word).

#include "build_r4b_card.h"
#ifdef OP1F_HOST
#include "mock_page_r2.h"                                   // the PC's stand-ins for the firmware
#endif
#include "build_h_chain.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef int i32;

typedef void (*LogFn)(int level, const char* file, int line, const char* format, ...);
typedef void* (*FindNodeFn)(void* screen, const char* id, int optional);   // 0x8fc25cc0: 0 when optional and missing
typedef void (*ApplyMatrixFn)(void* node, const u32* matrix);               // 0x8c03dbbe
typedef int (*ShiftFn)();                                                   // 0x8fc24ca4: non-zero while shift is held

#ifndef OP1F_HOST
#define STOCK_LOG ((LogFn)0x8c053a20u)
#define STOCK_FIND_NODE ((FindNodeFn)0x8fc25cc0u)
#define STOCK_APPLY_MATRIX ((ApplyMatrixFn)0x8c03dbbeu)
#define STOCK_SHIFT ((ShiftFn)0x8fc24ca4u)
#endif
// The unit's effects' names (as build_r6b_train.cpp's FX_NAME_ENTRY): the table 0x8490e288, entries of eight bytes.
#define FX_NAME_ENTRY(type) ((const char* const*)(0x8490e288u + 8u * (type)))

#define OWN_CARD op1f_card_fx_train
extern "C" const Op1fCard op1f_card_fx_train OP1F_NAMED("op1f_card_fx_train");

#include "op1f_wagon_art.h"
struct Op1fChainRacks { const char* name[4]; int away[4]; const char* refused; const Op1fWagonArt* art[4]; };
extern "C" void __attribute__((weak)) op1f_chain_racks(int host, Op1fChainRacks* out) OP1F_NAMED("op1f_chain_racks");
struct Op1fTrainStand { int knob; const char* name; char why[32]; };
extern "C" void __attribute__((weak)) op1f_train_stand(int host, Op1fTrainStand* out) OP1F_NAMED("op1f_train_stand");
extern "C" int __attribute__((weak)) op1f_train_gain_view(int place, int* showing) OP1F_NAMED("op1f_train_gain_view");
// build_r6c_chain.cpp: the tap's word and a wagon's ring
extern "C" void op1f_p62_tap_set(u32 word) OP1F_NAMED("op1f_p62_tap_set");
extern "C" u32 op1f_p62_scope_read(int host, int slot, int knob, int* out) OP1F_NAMED("op1f_p62_scope_read");

// The switch: option 0 of the card's options ask, asked as an optional name through a pointer the compiler cannot see
// through (tools/pack_build.py refuses a direct call to an optional name), as maestro asks it. Any answer but 1: off.
typedef int (*OptionAsk)(const Op1fCard* card, unsigned option);
#ifdef OP1F_HOST
extern "C" int op1f_option(const Op1fCard* card, unsigned option);
#else
extern "C" int __attribute__((weak)) op1f_option(const Op1fCard* card, unsigned option) asm("op1f_option");
#endif
enum { OPTION_LIGHT = 0 };
static int light_on() {
    OptionAsk ask = &op1f_option;
#ifndef OP1F_HOST
    asm volatile("" : "+d"(ask));
#endif
    return ask && ask(&OWN_CARD, OPTION_LIGHT) == 1;
}

static const char LOG_FILE[] = "../src/main/op1f_train_light.cpp";
enum { MASTER_HOST = 2 };

// ---------------------------------------------------------------- the contributor's page (their TRAIN v24)
// B1: independent audio snapshots drawn on a single horizontal baseline.
// The waveform is four simultaneous post-stage snapshots, not one chronological signal.
enum { WAGONS = OP1F_CHAIN_WAGONS, TYPES = 11, Q = 1024, NODE_DISPLAY = 0x5c, SEGMENTS = 30, POINTS = 31 };
static u32 screen_object[16];
static int screen_built, screen_failed;
static u8* scope[WAGONS][SEGMENTS];
static u8* dim_scope[WAGONS][SEGMENTS];
static u32 generation[WAGONS];
static int stale[WAGONS], samples[WAGONS][POINTS];
static int scope_host = -1, scope_slot = -1;
static void clear_wave(int k) {
    generation[k] = 0;
    stale[k] = 0;
    for (int j = 0; j < POINTS; ++j) samples[k][j] = 0;
}
static int wave_y(int sample, int j) {
    int y = (sample * 432) >> 15;
    // Sixfold display gain, with a soft knee above 36 px.
    if (y > 36) y = 36 + ((y - 36) >> 2);
    if (y < -36) y = -36 - ((-y - 36) >> 2);
    if (y > 50) y = 50;
    if (y < -50) y = -50;
    // Lift the midrange while preserving the quietest values and peak limit.
    int a = y < 0 ? -y : y;
    if (a > 2 && a < 50) {
        // Exact floor division by 48 for this bounded numerator (0..1152).
        // Divide by 16 first, then by 3 using a bounded multiply and shift.
        unsigned int numerator = (unsigned int)((a - 2) * (50 - a) * 2);
        int boost = (int)(((numerator >> 4) * 171u) >> 9);
        a += boost;
        if (a > 50) a = 50;
        y = y < 0 ? -a : a;
    }
    int edge = j < SEGMENTS - j ? j : SEGMENTS - j;
    if (edge < 4) y = (y * edge) >> 2;
    return (94 - y) * Q;
}
static u8* gain_panel;
static u8* cost_panel;
static u8* cost_fill;

static const char* stock_name(int type) { return *FX_NAME_ENTRY((u32)type); }
static const char* const label_ids[] = {"scope_name1", "scope_name2", "scope_name3", "scope_name4",
    "scope_dim1", "scope_dim2", "scope_dim3", "scope_dim4", "scope_red", "scope_master", "scope_gain", "scope_gainvalue"};
enum { LABELS = 12, LABEL_RED = 8, LABEL_MASTER = 9, LABEL_GAIN = 10, LABEL_GAINVALUE = 11 };
struct Label { u8* node; char old[24]; int refused; };
static Label labels[LABELS];
static void show(u8* n, int on) { if (n) n[NODE_DISPLAY] = (u8)(on ? 1 : 0); }
static u8* find(const char* id) { return (u8*)STOCK_FIND_NODE(screen_object, id, 1); }
static void matrix(u8* n, i32 sx, i32 shear, i32 tx, i32 ty) {
    if (!n) return;
    volatile u32 m[9];
    m[0] = (u32)sx; m[1] = (u32)shear; m[2] = 0; m[3] = 0; m[4] = Q;
    m[5] = 0; m[6] = (u32)tx; m[7] = (u32)ty; m[8] = Q;
    STOCK_APPLY_MATRIX(n, (const u32*)m);
}
static void build_screen() {
    if (screen_built || screen_failed) return;
    void* document = op1f_picture(&OWN_CARD, "fxlight.svg");
    if (!document) { screen_failed = 1; STOCK_LOG(1, LOG_FILE, 1, "light look: fxlight.svg could not be made"); return; }
    screen_object[1] = (u32)document;
    int found = 0;
    static const char hex[] = "0123456789abcdef";
    for (int k = 0; k < WAGONS; ++k) {
        for (int j = 0; j < SEGMENTS; ++j) {
            char id[] = "sc000";
            id[2] = '0' + k;
            id[3] = hex[j >> 4];
            id[4] = hex[j & 15];
            scope[k][j] = find(id);
            if (scope[k][j]) { ++found; }
            show(scope[k][j], 0);
            id[0] = 'd';
            dim_scope[k][j] = find(id);
            show(dim_scope[k][j], 0);
        }
    }
    for (int i = 0; i < LABELS; ++i) show(find(label_ids[i]), 0);
    gain_panel = find("scope_gainpanel"); cost_panel = find("scope_cost"); cost_fill = find("scope_costfill");
    show(gain_panel, 0); show(cost_panel, 0); show(cost_fill, 0);
    screen_built = 1;
    STOCK_LOG(3, LOG_FILE, 2, "light look: document ready, %d of 120 waveform segments found", found);
}
static int same(const char* a, const char* b) { for (int i = 0;; ++i) { if (a[i] != b[i]) return 0; if (!a[i]) return 1; } }
static void label(int index, const char* name, int x) {
    Label& l = labels[index];
    if (l.refused) return;
    char word[24]; int n = 0;
    for (; n < 23 && name[n]; ++n) word[n] = (name[n] >= 'A' && name[n] <= 'Z') ? name[n] + 32 : name[n];
    word[n] = 0;
    void* doc = (void*)screen_object[1];
    if (!same(l.old, word)) {
        if (!op1f_text_set(doc, label_ids[index], word, index < 9 ? 114 : 0, OP1F_CENTRE)) {
            l.refused = 1; STOCK_LOG(1, LOG_FILE, 9, "light look: could not make label %s", label_ids[index]); return;
        }
        for (int j = 0; j <= n; ++j) l.old[j] = word[j];
    }
    if (!l.node) l.node = (u8*)op1f_text_node(doc, label_ids[index]);
    if (index < 9) matrix(l.node, Q, 0, (x - 60) * Q, 0);
    show(l.node, 1);
}
static void names_hide() { for (int i = 0; i < LABELS; ++i) show(labels[i].node, 0); }
static void gain_text(char* out, int pct) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    int n = 0; if (pct == 100) { out[n++] = '1'; out[n++] = '0'; out[n++] = '0'; }
    else { int tens = 0; while (pct >= 10) { pct -= 10; ++tens; } if (tens) out[n++] = '0' + tens; out[n++] = '0' + pct; }
    out[n++] = '%'; out[n] = 0;
}
static void dress(int host, int place, const Op1fChainView& v) {
    Op1fChainRacks racks; for (int k = 0; k < WAGONS; ++k) { racks.name[k] = 0; racks.away[k] = 0; racks.art[k] = 0; } racks.refused = 0;
    if (&op1f_chain_racks) op1f_chain_racks(host, &racks);
    Op1fTrainStand stand; stand.knob = -1; stand.name = 0; stand.why[0] = 0;
    if (&op1f_train_stand) op1f_train_stand(host, &stand);
    if (scope_host != host || scope_slot != v.slot) {
        for (int k = 0; k < WAGONS; ++k) clear_wave(k);
        scope_host = host;
        scope_slot = v.slot;
    }
    names_hide();
    int gain_showing = 0; int gain = &op1f_train_gain_view ? op1f_train_gain_view(place, &gain_showing) : -1;
    int gain_up = gain >= 0 && gain_showing;
    for (int p = 0; p < WAGONS; ++p) {
        int k = v.order[p] & 3, t = v.type[k];
        int has = t >= 0 && t < TYPES && !racks.away[k];
        int on = has && (v.coupled[k] || k == v.mirror) && !v.bypassed;
        const char* name = racks.name[k] ? racks.name[k] : (has ? stock_name(t) : "none");
        int limited = v.full && (stand.knob == k || (stand.knob < 0 && v.refused_knob == k));
        if (limited) {
            if (stand.knob == k && stand.name) name = stand.name;
            else if (racks.refused) name = racks.refused;
            else if (v.refused_type >= 0 && v.refused_type < TYPES) name = stock_name(v.refused_type);
        }
        label(k + (limited ? 4 : 0), name, 60 + p * 120);
        if (limited) label(LABEL_RED, "cpu limit", 60 + p * 120);
        if (!on) clear_wave(k);
        else {
            int snapshot[POINTS];
            u32 seq = op1f_p62_scope_read(host, v.slot, k, snapshot);
            if (seq && seq != generation[k]) {
                generation[k] = seq;
                stale[k] = 0;
                for (int j = 0; j < POINTS; ++j) samples[k][j] = snapshot[j];
            } else if (stale[k] < 8) { ++stale[k]; }
            if (stale[k] >= 8) {
                for (int j = 0; j < POINTS; ++j) samples[k][j] = 0;
            }
        }
        for (int j = 0; j < SEGMENTS; ++j) {
            int y1 = wave_y(samples[k][j], j);
            int y2 = wave_y(samples[k][j + 1], j + 1);
            matrix(limited ? dim_scope[k][j] : scope[k][j], Q, (y2 - y1) >> 2, (p * 120 + j * 4) * Q, y1);
            show(scope[k][j], !gain_up && !limited);
            show(dim_scope[k][j], !gain_up && limited);
        }
    }
    if (host == MASTER_HOST) label(LABEL_MASTER, "master", 0);
    show(gain_panel, gain_up);
    if (gain_up) { char amount[8]; gain_text(amount, gain); label(LABEL_GAIN, "auto gain", 0); label(LABEL_GAINVALUE, amount, 0); }
    int shift = STOCK_SHIFT() != 0;
    int pct = v.cost_percent < 0 ? 0 : (v.cost_percent > 100 ? 100 : v.cost_percent);
    show(cost_panel, shift); show(cost_fill, shift && pct > 0);
    matrix(cost_fill, pct * 1229, 0, 180 * Q, 208 * Q);
}
static void undress() {                                     // their op1f_train_frame's path with nothing to dress
    scope_host = -1;
    names_hide();
    for (int k = 0; k < WAGONS; ++k) {
        for (int j = 0; j < SEGMENTS; ++j) { show(scope[k][j], 0); show(dim_scope[k][j], 0); }
    }
    show(gain_panel, 0); show(cost_panel, 0); show(cost_fill, 0);
}

// ---------------------------------------------------------------- what build_r6b_train.cpp asks

static void* volatile light_doc;                    // the document while the switch is on and it is made, else 0

// Once a frame, before the train is dressed: the light look's document while the switch is on (made at the first such
// frame; 0 when it could not be made, and then for good), 0 while it is off. Off: the tap stopped.
extern "C" void* op1f_p62_light_want() OP1F_NAMED("op1f_p62_light_want");
extern "C" void* op1f_p62_light_want() {
    if (!light_on()) {
        if (light_doc) { light_doc = 0; undress(); }
        op1f_p62_tap_set(0);
        return 0;
    }
    build_screen();
    light_doc = screen_built ? (void*)screen_object[1] : 0;
    if (!light_doc) op1f_p62_tap_set(0);
    return light_doc;
}

// Once a frame while the base holds the light document as the page: the host's train dressed for the place (the
// view's slot), the tap on for that host; place below 0: nothing dressed, the tap off.
extern "C" void op1f_p62_light_dress(int host, int place, const Op1fChainView* view) OP1F_NAMED("op1f_p62_light_dress");
extern "C" void op1f_p62_light_dress(int host, int place, const Op1fChainView* view) {
    if (!screen_built || host < 0 || place < 0) { op1f_p62_tap_set(0); undress(); return; }
    op1f_p62_tap_set((u32)host + 1u);
    dress(host, place, *view);
}
