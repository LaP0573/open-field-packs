// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step P62, the pack sidechain (version 11): the light look of the duck page, drawn when the card's option
// "light visuals" is on (the recipe's options ask; sidechain/build_r4b_duck.cpp reads it and calls light_screen first).
// The drawing is an outside contributor's (open-field-packs' sidechain, their version 20, forked from our published
// sidechain 10): their "minimal envelope skin" of build_r4b_duck.cpp, its code as they wrote it, with four changes:
//   * it is a part of sidechain/build_r4b_duck.cpp (included there, ahead of op1f_duck_screen), so the page's own state
//     (the parameters, the envelopes, the detector, the face, the card) is read as their copy read it, and their
//     `show` and `det_log_max` are the file's own (the same code), as is `op1f_duck_frames`;
//   * the screen it set up is kept in a word of its own (light_seen), so that the file's own page sets itself up as
//     before when the look is off; on a new screen only the light page is found (and hidden), the rest of its nodes
//     when the look is first drawn;
//   * their op1f_duck_screen is light_screen, which answers 0, and draws nothing, while the option is off or the
//     picture has no light page (then the file's own page is drawn); it hides the light page as the look goes off and
//     the file's own page as it comes on, each again on the next update (no restart);
//   * their knob order (their LIGHT_KNOBS below, which their labels name) holds only while the look is drawn.
// The picture is theirs: the served signalflow.svg (and signalflow4.svg) is our sidechain 10's with one group more
// before its end, `dkclean` (their page), so one picture carries both looks; the off look hides that group.
//
// GUI thread only; nothing here runs on the audio thread. Nothing is divided but by udiv (the module links no runtime).

#include "build_p62_duck_skin.h"

// ---- minimal envelope skin (GUI thread) ---------------------------------------------------
enum { SKIN_N = 28, SKIN_X0 = 29, SKIN_X1 = 451, SKIN_TOP = 103, SKIN_BOTTOM = 212, SKIN_GAIN_BOTTOM = SKIN_BOTTOM - 14 };
static void* light_seen;
static u8 *skin_flow, *skin_old, *skin_page, *skin_marker;
static u8* skin_label[3][4];
static u8* skin_track[8];
static u8* skin_glyph[4][7][24];
static u8* skin_visible[4][7];
static i32 skin_glyph_x[4][7];
static u8 *skin_fill[SKIN_N], *skin_tri[SKIN_N], *skin_edge[SKIN_N], *skin_join[SKIN_N+1];
static u32 skin_key = 0xffffffffu;
static int skin_face = -1, skin_page_key = -1;
static u8* skin_node(void* screen, const char* id) { return (u8*)STOCK_FIND_NODE(screen,id,1); }
static void matrix(u8* n,i32 a,i32 b,i32 c,i32 d,i32 x,i32 y) {
    if(!n) return;
    u32 m[9]={(u32)a,(u32)b,0,(u32)c,(u32)d,0,(u32)x,(u32)y,FIXED_ONE};
    STOCK_APPLY_MATRIX(n,m);
}
static void move(u8* n,i32 x,i32 y) { matrix(n,FIXED_ONE,0,0,FIXED_ONE,x,y); }
static char digit(u32 n) { return (char)('0'+n); }
static void two(char* p,u32 n) { u32 q=udiv(n,10); p[0]=digit(q);p[1]=digit(n-q*10); }
static u8* numbered(void* screen,char kind,u32 n) { char id[6]={'s','c',kind,'0','0',0};two(id+3,n);return skin_node(screen,id); }
static void skin_setup(void* screen) {
    light_seen=screen;skin_flow=skin_node(screen,"flow");skin_old=skin_node(screen,"duck");skin_page=skin_node(screen,"dkclean");skin_marker=skin_node(screen,"scmarker");
    skin_key=0xffffffffu;skin_face=-1;skin_page_key=-1;
    for(u32 p=0;p<3;++p)for(u32 c=0;c<4;++c) {
        char id[6]={'s','c','l',digit(p),digit(c),0};
        skin_label[p][c]=(p!=2||c==0)?skin_node(screen,id):0;show(skin_label[p][c],0);move(skin_label[p][c],(14-(i32)c*9)*FIXED_ONE,9*FIXED_ONE);
    }
    for(u32 c=0;c<4;++c)for(u32 k=0;k<7;++k) {
        skin_visible[c][k]=0;skin_glyph_x[c][k]=-1;
        const char* set=GLYPH_SETS[c][k];
        for(u32 j=0;set[j]&&j<24;++j){char id[8]={'s','c','g',digit(c),digit(k),'0','0',0};two(id+5,j);skin_glyph[c][k][j]=skin_node(screen,id);show(skin_glyph[c][k][j],0);}
    }
    for(u32 i=0;i<SKIN_N;++i){skin_fill[i]=numbered(screen,'f',i);skin_tri[i]=numbered(screen,'t',i);skin_edge[i]=numbered(screen,'e',i);}
    for(u32 i=0;i<=SKIN_N;++i)skin_join[i]=numbered(screen,'j',i);
    for(u32 i=0;i<8;++i){char id[5]={'s','c','n',digit(i+1),0};skin_track[i]=skin_node(screen,id);show(skin_track[i],0);}
    show(skin_marker,0);
}
static char* append(char* out,const char* in) {while(*in)*out++=*in++;*out=0;return out;}
static char* number(char* out,u32 n) {
    char tmp[5];u32 k=0;do{u32 q=udiv(n,10);tmp[k++]=digit(n-q*10);n=q;}while(n&&k<5);
    while(k) { *out++=tmp[--k]; } *out=0;return out;
}
static void value_num(char* out,u32 n,const char* suffix){append(number(out,n),suffix);}
static u32 block_ms(u32 n){return udiv(n*64000u+22050u,44100u);}
static void skin_text(u32 c,const char* str) {
    u32 len=0;while(str[len]&&len<7)++len;
    // Glyph advance = 24 px * 1233/2048, approximately 14.45 px.
    const i32 adv=14797;
    i32 start=(74+(i32)c*111)*FIXED_ONE-(i32)(len*adv)/2;
    for(u32 k=0;k<7;++k){u8* next=0; if(k<len&&str[k]!=' '){const char* set=GLYPH_SETS[c][k];for(u32 j=0;set[j]&&j<24;++j)if(set[j]==str[k]){next=skin_glyph[c][k][j];break;}}
        if(next!=skin_visible[c][k]){show(skin_visible[c][k],0);show(next,1);skin_visible[c][k]=next;skin_glyph_x[c][k]=-1;}
        i32 x=start+(i32)k*adv;if(next&&x!=skin_glyph_x[c][k]){move(next,x,72*FIXED_ONE);skin_glyph_x[c][k]=x;}
    }
}
struct SkinPath {i32 start,attack_end,hold_end,end,low;};
static SkinPath skin_path(const Params& p,int on){
    SkinPath g;
    // Each duration has its own fixed nonlinear visual scale; no phase competes for space.
    g.start=(79-(i32)udiv(30u*p.pre,99u))*FIXED_ONE;
    u32 a=DUCK_ATTACK_BLOCKS[p.attack], h=DUCK_HOLD_BLOCKS[p.hold], r=DUCK_RELEASE_BLOCKS[p.release];
    // Minimum attack is a one-pixel drop; keep all maxima inside the 480px canvas.
    u32 aw=1+udiv(44u*(a-1),33u);
    u32 hw=4+udiv(96u*h*799u,679u*(h+120u));
    u32 rw=8+udiv(212u*r*1538u,1358u*(r+180u));
    g.attack_end=g.start+(i32)(aw*FIXED_ONE);
    g.hold_end=g.attack_end+(i32)(hw*FIXED_ONE);
    g.end=g.hold_end+(i32)(rw*FIXED_ONE);
    g.low=SKIN_TOP*FIXED_ONE+(on?(i32)udiv((u32)((SKIN_GAIN_BOTTOM-SKIN_TOP)*FIXED_ONE)*p.amount,99u):0);
    return g;
}
static i32 interp(i32 a,i32 b,u32 k,u32 n){return a+(i32)udiv((u32)(b-a)*k,n);}
static i32 gain_y(i32 gain){if(gain<0)gain=0;if(gain>GAIN_ONE)gain=GAIN_ONE;return SKIN_GAIN_BOTTOM*FIXED_ONE-((gain*(SKIN_GAIN_BOTTOM-SKIN_TOP))>>5);}
static void skin_segment(u32 i,i32 x1,i32 y1,i32 x2,i32 y2){
    i32 w=x2-x1, low=y1>y2?y1:y2, base=SKIN_BOTTOM*FIXED_ONE;
    // Opaque overlaps prevent antialiasing cracks. Stay within the graph bounds.
    i32 left=x1-(i?FIXED_ONE/2:0), right=x2+(i+1<SKIN_N?FIXED_ONE/2:0);
    i32 rect_top=low>SKIN_TOP*FIXED_ONE+FIXED_ONE/2?low-FIXED_ONE/2:low;
    show(skin_fill[i],base>rect_top);if(base>rect_top)matrix(skin_fill[i],right-left,0,0,base-rect_top,left,rect_top);
    show(skin_tri[i],y1!=y2);if(y1<y2)matrix(skin_tri[i],w+FIXED_ONE,0,0,y2-y1,left,y1);else if(y2<y1)matrix(skin_tri[i],-w-FIXED_ONE,0,0,y1-y2,right,y2);
    matrix(skin_edge[i],w,y2-y1,0,FIXED_ONE,x1,y1);move(skin_join[i],x1,y1);
}
static void skin_graph(const SkinPath& g,u32 shape){
    i32 top=SKIN_TOP*FIXED_ONE;
    skin_segment(0,SKIN_X0*FIXED_ONE,top,g.start,top);
    skin_segment(1,g.start,top,g.attack_end,g.low);
    skin_segment(2,g.attack_end,g.low,g.hold_end,g.low);
    i32 x=g.hold_end,y=g.low;
    for(u32 k=1;k<=24;++k){i32 nx=interp(g.hold_end,g.end,k,24);i32 u=(i32)udiv(k<<15,24);i32 ny=g.low-(((g.low-top)>>5)*shape_curve(u,shape)>>10);skin_segment(k+2,x,y,nx,ny);x=nx;y=ny;}
    skin_segment(27,g.end,top,SKIN_X1*FIXED_ONE,top);move(skin_join[28],SKIN_X1*FIXED_ONE,top);
}

// Their op1f_duck_screen, asked first by ours on every update of the signal-flow screen. Answers 1 when it drew the
// light look (ours then does nothing), 0 when the look is off or the picture has no light page (ours draws its page).
static u8 light_found;                                                      // P62: skin_setup ran for light_seen
static int light_screen(u8* screen) {
    if(light_seen!=(void*)screen){                                          // P62: a new screen: its light page hidden; the
        light_seen=screen;light_found=0;light_active=0;                     // rest of its nodes found when the look is first drawn
        skin_page=skin_node(screen,"dkclean");show(skin_page,0);
    }
    if(!light_wanted()){
        if(light_active){show(skin_page,0);light_active=0;shown_face=-1;}   // P62: the look goes off: ours shows its faces again
        return 0;
    }
    if(!light_found){skin_setup(screen);light_found=1;}
    if(!skin_flow||!skin_page)return 0; // no replacement artwork: do not operate on stock nodes
    if(!light_active){light_active=1;skin_face=-1;skin_key=0xffffffffu;skin_page_key=-1;}   // P62: the look comes on: all drawn anew
    int f=face;if(f!=skin_face){show(skin_flow,f==FACE_FLOW);show(skin_old,0);show(skin_page,f==FACE_DUCK);skin_face=f;}
    if(f!=FACE_DUCK)return 1;
    ++op1f_duck_frames;
    u32 t=selected_track();const Params& p=params[t];u32 src=source_live(p.source,tracks_here());int on=src&&!bypass[t];
    int shift=STOCK_SHIFT_HELD()!=0, beat=src==SOURCE_BEAT;
    int pk=shift?(beat?2:1):0;
    if(pk!=skin_page_key){for(u32 j=0;j<3;++j)for(u32 c=0;c<4;++c)show(skin_label[j][c],j==0?pk==0:(j==1?pk!=0&&!(pk==2&&c==0):pk==2&&c==0));skin_page_key=pk;}
    char a[9],b[9],c[9],d[9];
    if(!shift){
        char* q=a;if(bypass[t])q=append(q,"BYP");else if(!src)q=append(q,"OFF");else if(beat)q=append(q,"BEAT");else q=number(q,src);
        value_num(b,block_ms(DUCK_ATTACK_BLOCKS[p.attack])," ms");value_num(c,block_ms(DUCK_HOLD_BLOCKS[p.hold])," ms");
        if(card_frames&&card_index==CARD_SHAPE){const char* const shapes[]={"OUT","IN","LIN","S"};append(d,shapes[card_value&3]);}else value_num(d,block_ms(DUCK_RELEASE_BLOCKS[p.release])," ms");
    }else{
        if(beat){const char* const divs[]={"1/2","1/4","1/8","1/16"};append(a,divs[p.div&3]);}
        else{u32 db=udiv(60u*(99u-p.sens)+49,99);char* q=a;if(db)*q++='-';value_num(q,db," dB");}
        value_num(b,udiv((u32)p.pre*9000u+22050u,44100u)," ms");value_num(c,udiv((u32)p.amount*100u+49,99u),"%");value_num(d,TONE_HZ[p.tone]," Hz");
    }
    skin_text(0,a);skin_text(1,b);skin_text(2,c);skin_text(3,d);
    // Dedicated neutral digits sit above the graph in draw order, inside the visible 224px capture.
    for(u32 i=0;i<8;++i){show(skin_track[i],i==t);if(i==t)move(skin_track[i],423*FIXED_ONE,197*FIXED_ONE);}
    SkinPath g=skin_path(p,on);
    u32 key=(u32)p.attack|((u32)p.hold<<7)|((u32)p.release<<14)|((u32)p.amount<<21)|((u32)p.shape<<28)|((u32)(on!=0)<<30);
    // Pre has its own cache word to avoid hash collisions with the timing and amount fields.
    static u32 last_pre=100;
    if(key!=skin_key||last_pre!=p.pre){skin_graph(g,p.shape);skin_key=key;last_pre=p.pre;}
    if(on&&!beat){i32 level=det[src-1].gui_peak;det[src-1].gui_peak=0;if(level>det_log_max)det_log_max=level;}
    // Read only the existing audio-thread envelope; no audio or persistence changes.
    const Env& e=env[t];u32 phase=e.phase,len=e.len?e.len:1,pos=e.pos;if(pos>len)pos=len;
    i32 x=g.start,y=gain_y(e.gain);
    if(phase==PHASE_ATTACK)x=interp(g.start,g.attack_end,pos,len);
    else if(phase==PHASE_HOLD)x=interp(g.attack_end,g.hold_end,pos,len);
    else if(phase==PHASE_RELEASE)x=interp(g.hold_end,g.end,pos,len);
    else y=SKIN_TOP*FIXED_ONE;
    move(skin_marker,x,y);show(skin_marker,on);
    return 1;
}
