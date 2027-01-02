/* Step R93, the pack 8 tracks (version 30): the places of build_r93_tape_type.cpp that need the registers by hand. No
 * instruction of the firmware is in this file.
 */
.section .text
.align 2

/* In the loading of a tape (0x8c0d6cd0), in the stead of the call of the clips' loader: R0 the store, R6 1 for a tape
 * just made. The flag is noted for the decision at the loader's end. */
.global op1f_clips_load_tape
.type op1f_clips_load_tape, STT_FUNC
op1f_clips_load_tape:
    P1.H = op1f_tape_fresh;
    P1.L = op1f_tape_fresh;
    [P1] = R6;
    P1.H = op1f_clips_load;
    P1.L = op1f_clips_load;
    JUMP (P1);
.size op1f_clips_load_tape, .-op1f_clips_load_tape

/* The tape list's titles by type, the studio's entry (the word 0x848da6b4): R6 takes the title, the drawing goes on
 * where every entry does. P1 held the jump's own address. */
.global op1f_list_title
.type op1f_list_title, STT_FUNC
op1f_list_title:
    P1.H = op1f_list_title_text;
    P1.L = op1f_list_title_text;
    R6 = [P1];
    P1.H = 0x8fc8;
    P1.L = 0x6958;
    JUMP (P1);
.size op1f_list_title, .-op1f_list_title

/* In the list's drawing (0x8fc86bd6), the product of the type and the bar's length with a store beside it: the same
 * with our place on the bar in R2, which the firmware had made of the type. Every other register as it was. */
.global op1f_list_bar
.type op1f_list_bar, STT_FUNC
op1f_list_bar:
    [--SP] = P0;
    P0.H = op1f_list_bar_place;
    P0.L = op1f_list_bar_place;
    R2 = [P0];
    P0 = [SP++];
    (R3:2) = R2 * R0 (IS,NS);
    [FP - 0x50] = R6;
    RTS;
.size op1f_list_bar, .-op1f_list_bar

/* The firmware's own first instructions of the drawing we stand in front of, put here by the loader. */
.section .bss
.balign 4
.global op1f_list_show_room
.type op1f_list_show_room, STT_OBJECT
op1f_list_show_room:
    .space 16
.size op1f_list_show_room, .-op1f_list_show_room
