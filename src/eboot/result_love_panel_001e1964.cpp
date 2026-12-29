/* HSTMATCH module=EBOOT.BIN start=0x001e1964 end=0x001e1c40 symbol=FUN_001e1964 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): typed panel, rectangles and animators; no lifetime pragma; the table is made with new, its cells by one helper; exact match verified; names and types await human review. */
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

extern TeamSlot DAT_003417b8[];
static inline TeamSlot *SlotAt(int i) { return &DAT_003417b8[i]; }

extern char DAT_002ebcf4[];
extern char DAT_002ebd24[];
extern char DAT_002ebd28[];
extern char DAT_002ebd38[];
extern char DAT_002ebd3c[];
extern char DAT_002ebd44[];
extern char DAT_002ebd54[];
extern char DAT_002ebd58[];
extern char DAT_002ebb74[];
extern char DAT_002c7068[];

/* Text table made here for the panel; its constructor is the one of the scene menus' base. */
struct SceneMenuBase {
    virtual void s0();
    char pad04[0xc];
    SceneMenuBase();
};

extern "C" {
Game *FUN_001ee200();
void FUN_00064bf4(void *, void *, int, void *);
void *FUN_0006517c(void *, int, int);
void FUN_00014934(void *, void *);
void *FUN_00014d64(void *, void *);
void FUN_000143b0(Tmp *, void *, int);
void FUN_000111c0(void *, Tmp *, int);
void FUN_001041dc(void *, void *, void *, int);
void FUN_00103540(void *, float);
void FUN_001037c8(void *, int);
void FUN_00216e90(void *, void *, void *, int);
void FUN_00216f14(void *, void *, void *, int);
void FUN_00217778(void *, void *);
void FUN_00217614(void *, void *);

/* Fills a cell of the table with two texts, then a formatted number. */
static inline void SetScore(void *table, int row, void *text, void *text2, int value)
{
    void *cell = FUN_0006517c(table, row, 0);
    FUN_00014934(cell, text);
    void *end = FUN_00014d64(cell, text2);
    Tmp digits;
    FUN_000143b0(&digits, DAT_002ebd3c, value);
    FUN_000111c0(end, &digits, 3);
}

/* Builds the panel: its texts from the ids of the two chosen slots, then the layout and its animations. */
void FUN_001e1964(LovePanel *o)
{
    int a = 0;
    int b = 0;
    if (FUN_001ee200()->f3cc != -1) {
        a = SlotAt(FUN_001ee200()->f3cc)->id;
    }
    if (FUN_001ee200()->f3d0 != -1) {
        b = SlotAt(FUN_001ee200()->f3d0)->id;
    }
    void *p = new SceneMenuBase;
    FUN_00064bf4(p, DAT_002ebcf4, 1, DAT_002ebd24);
    SetScore(p, 2, DAT_002ebd28, DAT_002ebd38, a);
    SetScore(p, 3, DAT_002ebd44, DAT_002ebd54, b);
    FUN_001041dc(o->layout, p, DAT_002ebd58, 0);
    FUN_00103540(o->layout, 2900.0f);
    FUN_001037c8(o->layout, -256);
    FUN_00216e90(o->widgets, o->layout, DAT_002ebb74, 5);
    FUN_00216f14(o->slots, o->widgets, DAT_002c7068, 20);
    o->left = o->slots[17].rect->s4;
    o->top = o->slots[17].rect->s6;
    o->right = o->slots[17].rect->s8;
    o->bottom = o->slots[17].rect->s10;
    Rect *r = o->slots[17].rect;
    o->widgets[3]->Set(0, r->s4, r->s6, r->s8, r->s10);
    FUN_00217778(&o->layoutAnim, o->layout);
    FUN_00217614(&o->animations[0], o->slots[8].rect);
    FUN_00217614(&o->animations[1], o->slots[6].rect);
    FUN_00217614(&o->animations[2], o->slots[9].rect);
    FUN_00217614(&o->animations[3], o->slots[10].rect);
    FUN_00217614(&o->animations[4], o->slots[5].rect);
    FUN_00217614(&o->animations[5], o->slots[0].rect);
    FUN_00217614(&o->animations[6], o->slots[1].rect);
}
}
