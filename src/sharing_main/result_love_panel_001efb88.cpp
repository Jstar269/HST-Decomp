/* HSTMATCH module=hstp_trans_main.prx start=0x001efb88 end=0x001efe64 symbol=FUN_001efb88 lang=c++ */
/* Clone of src/eboot/result_love_panel_001e1964.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): typed panel, rectangles and animators; no lifetime pragma; the table is made with new, its cells by one helper; exact match verified; names and types await human review. */
#pragma exceptions off
#include "hst/animator.h"
#include "hst/slot_block.h"

struct Game { char pad[0x3cc]; int f3cc; int f3d0; };
struct Tmp { int a, b; };
struct Rect { short pad0, pad2; short s4, s6, s8, s10; };

class Widget {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void Set(int, int, int, int, int);
};

struct PanelSlot {
    Rect *rect;
    char pad04[0x10];
};

struct LovePanel {
    char pad00[0x1f4];
    void *layout;
    Widget *widgets[5];
    PanelSlot slots[20];
    int left, top, right, bottom;
    Animator layoutAnim;
    char pad438[4];
    Animator animations[7];
};

extern TeamSlot DAT_003eaaf0[];
static inline TeamSlot *SlotAt(int i) { return &DAT_003eaaf0[i]; }

extern char DAT_00393c00[];
extern char DAT_00393c30[];
extern char DAT_00393c34[];
extern char DAT_00393c44[];
extern char DAT_00393c48[];
extern char DAT_00393c50[];
extern char DAT_00393c60[];
extern char DAT_00393c64[];
extern char DAT_00393a80[];
extern char DAT_002d74a8[];

/* Text table made here for the panel; its constructor is the one of the scene menus' base. */
struct SceneMenuBase {
    virtual void s0();
    char pad04[0xc];
    SceneMenuBase();
};

extern "C" {
Game *FUN_001fc5c8();
void FUN_00065ab8(void *, void *, int, void *);
void *FUN_000661a8(void *, int, int);
void FUN_00014934(void *, void *);
void *FUN_00014d64(void *, void *);
void FUN_000143b0(Tmp *, void *, int);
void FUN_000111c0(void *, Tmp *, int);
void FUN_00109b08(void *, void *, void *, int);
void FUN_00108e6c(void *, float);
void FUN_001090f4(void *, int);
void FUN_00225e94(void *, void *, void *, int);
void FUN_00225f18(void *, void *, void *, int);
void FUN_00226820(void *, void *);
void FUN_002266bc(void *, void *);

/* Fills a cell of the table with two texts, then a formatted number. */
static inline void SetScore(void *table, int row, void *text, void *text2, int value)
{
    void *cell = FUN_000661a8(table, row, 0);
    FUN_00014934(cell, text);
    void *end = FUN_00014d64(cell, text2);
    Tmp digits;
    FUN_000143b0(&digits, DAT_00393c48, value);
    FUN_000111c0(end, &digits, 3);
}

/* Builds the panel: its texts from the ids of the two chosen slots, then the layout and its animations. */
void FUN_001efb88(LovePanel *o)
{
    int a = 0;
    int b = 0;
    if (FUN_001fc5c8()->f3cc != -1) {
        a = SlotAt(FUN_001fc5c8()->f3cc)->id;
    }
    if (FUN_001fc5c8()->f3d0 != -1) {
        b = SlotAt(FUN_001fc5c8()->f3d0)->id;
    }
    void *p = new SceneMenuBase;
    FUN_00065ab8(p, DAT_00393c00, 1, DAT_00393c30);
    SetScore(p, 2, DAT_00393c34, DAT_00393c44, a);
    SetScore(p, 3, DAT_00393c50, DAT_00393c60, b);
    FUN_00109b08(o->layout, p, DAT_00393c64, 0);
    FUN_00108e6c(o->layout, 2900.0f);
    FUN_001090f4(o->layout, -256);
    FUN_00225e94(o->widgets, o->layout, DAT_00393a80, 5);
    FUN_00225f18(o->slots, o->widgets, DAT_002d74a8, 20);
    o->left = o->slots[17].rect->s4;
    o->top = o->slots[17].rect->s6;
    o->right = o->slots[17].rect->s8;
    o->bottom = o->slots[17].rect->s10;
    Rect *r = o->slots[17].rect;
    o->widgets[3]->Set(0, r->s4, r->s6, r->s8, r->s10);
    FUN_00226820(&o->layoutAnim, o->layout);
    FUN_002266bc(&o->animations[0], o->slots[8].rect);
    FUN_002266bc(&o->animations[1], o->slots[6].rect);
    FUN_002266bc(&o->animations[2], o->slots[9].rect);
    FUN_002266bc(&o->animations[3], o->slots[10].rect);
    FUN_002266bc(&o->animations[4], o->slots[5].rect);
    FUN_002266bc(&o->animations[5], o->slots[0].rect);
    FUN_002266bc(&o->animations[6], o->slots[1].rect);
}
}
