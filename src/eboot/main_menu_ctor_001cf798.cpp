/* HSTMATCH module=EBOOT.BIN start=0x001cf798 end=0x001d059c symbol=__ct__8MenuTaskFv lang=c++ helpers=FUN_001d08f0@0x001d08f0-0x001d091c */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6; started from the near-miss draft of lane big; layout from hst/wheel_slots.h); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the pointers w and wheel beside this, which make MWCC keep the byte offsets and the row pointer of the table loops; a null result of new is stored back through an inline that takes a const reference, which leaves the empty slot after the first branch out of the wheel's constructor. */
#include "hst/wheel_slots.h"

struct TaskBase;
extern "C" void FUN_0001f06c(TaskBase *);

/* The scenes left behind, newest first, after the present one. */
struct SceneHistory {
    int current;
    int past[10];
};

struct MenuGame {
    char pad00[0x40];
    void *screen;                       /* 0x40 */
};

struct TaskBase {
    const void *vtable;
    char pad04[0x3c - 4];
    TaskBase() { FUN_0001f06c(this); }
};

struct MenuTask : TaskBase {
    Wheel *wheel;                       /* 0x3c */
    MenuTask();
};

struct SpriteGroup;
struct Ticks { unsigned lo, hi; };
struct DateTime { unsigned short part[8]; };

extern "C" {
extern const char DAT_00309364[];       /* functions of the task */
extern void *DAT_002cfc8c;
extern MenuGame *DAT_003386c8;
extern MenuTask *DAT_0034a120;
extern void *DAT_0034a124;
extern int DAT_0034a12c;
extern unsigned char DAT_0034a128;
extern unsigned char DAT_0034a129;
extern int DAT_0034a104;
extern SceneHistory DAT_0034a678;
extern char DAT_0030ab9c[];
extern char DAT_0030ebf4[];
extern char DAT_0034179c[];
extern void *DAT_003415ac;
extern void *DAT_00331b84;
extern void *DAT_00338ac4;
extern const char DAT_002ead7c[];       /* "menu/105_main_menu_1.xb" */
extern const char DAT_002ead94[];       /* "menu/105_main_menu_0.xb" */
extern const char *const DAT_002eacfc[6];     /* the names of the six pictures */
extern const char *const DAT_002ead14[6];     /* the names of the six places */
extern const char *const DAT_002ead6c[4];     /* the names of the four arrows */
extern const char DAT_002c6c98[];       /* "data/menu/mainmenu/mainmenu.lay" */
extern const char DAT_002c6c94[];       /* "bg" */
extern const char DAT_002c6c88[];       /* "court_bg0" */
extern const char DAT_002c6c7c[];       /* "ringicon" */
extern const char DAT_002c6c70[];       /* "icon_light0" */
extern const char DAT_002c6c64[];       /* "tennisball0" */
extern const char DAT_002c6c58[];       /* "tennisball0" */
extern const char DAT_002c6c4c[];       /* "i_title0" */
extern const char DAT_002c6c44[];       /* "new0" */
extern const char DAT_002c6c3c[];       /* "l_comp0" */
extern const char DAT_002c6c34[];       /* "title" */
extern const char DAT_002c6c2c[];       /* "title0" */
extern const char DAT_002c6c24[];       /* "letter" */
extern const char DAT_002c6c04[];       /* "MainMenu: return state -> %d\n", here and in the next ten */
extern const char DAT_002c6be4[];
extern const char DAT_002c6bc4[];
extern const char DAT_002c6ba4[];
extern const char DAT_002c6b84[];
extern const char DAT_002c6b64[];
extern const char DAT_002c6b44[];
extern const char DAT_002c6b24[];
extern const char DAT_002c6b04[];
extern const char DAT_002c6ae4[];
extern const char DAT_002c6ac4[];
extern const char DAT_002c6a9c[];       /* "ERROR: sceRtcGetCurrentTick(): 0x%08x\n" */

void *FUN_00000bcc(unsigned);
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void FUN_000114c0(void *, int, unsigned);
int FUN_0001342c(void);
void FUN_0001bfb4(void *, void *, unsigned);
void FUN_0001cad0(void *, int, const char *);
void FUN_0001cb88(void *);
void *FUN_0001cbfc(void);
unsigned FUN_0001cc54(void);
void FUN_0001dd24(void *);
void FUN_00049094(int);
void FUN_00054330(Vec4 *, const Vec4 *);
Vec4 *FUN_0006de18(Vec4 *, float, float, float, float);
void *FUN_0008d994(MenuGame *);
void FUN_000ffb3c(Rect *, bool);
void FUN_000ffca4(Rect *);
SpriteGroup *FUN_001026b8(SpriteGroup *, const char *);
int FUN_0010276c(SpriteGroup *, const char *);
Rect *FUN_00102a88(SpriteGroup *, const char *, int);
void FUN_00103128(Wheel *);
void FUN_00103540(void *, float);
void FUN_001037c8(void *, short);
void FUN_00104118(Wheel *, const char *, void *);
void FUN_0019cf80(void *);
int FUN_0019d230(void);
void FUN_001b2cd0(void *, int);
int FUN_001d0608(DateTime *);
void FUN_001d0610(WheelWindows *);
void FUN_001d0618(WheelDialog *, int);
void FUN_001d0624(WheelDialog *, int);
void FUN_001d091c(WheelWindows *);
void FUN_001d0950(Wheel *, int);
void FUN_001d31c0(WheelDialog *, WheelGuide *);
void FUN_001d31c8(Wheel *);
void FUN_001d31d8(Wheel *);
void FUN_001d31e8(Wheel *);
void FUN_001d3564(Wheel *);
void FUN_001d43b4(Wheel *);
void FUN_001d57f0(Wheel *, int, int);
void FUN_001d61e4(Rect *);
int FUN_001d61ec(const Rect *);
int FUN_001d6200(const Rect *);
short FUN_001d6208(const Rect *);
short FUN_001d621c(const Rect *);
short FUN_001d6240(const Rect *);
void FUN_001d6264(WheelCell *, unsigned *);
Rect *FUN_001d6280(SpriteGroup *, const char *);
void FUN_001d6288(void *, int);
void FUN_001d62f8(SpriteGroup *, void **);
SpriteGroup *FUN_001d6304(Wheel *, const char *, int);
void FUN_001d630c(Wheel *);
void FUN_001d688c(void *);
int FUN_001d9eb0(int);
int FUN_0022c928(int);
int FUN_0022c988(int);
void FUN_002310d0(void *, int);
void FUN_00232c08(void *);
void FUN_0026bf18(WheelWindows *, int);
void FUN_0027fed8(WheelArrow *, Rect *, bool);
void FUN_00281090(void *);
void FUN_002a1a64(WheelGuide *, int);
void FUN_002a1d7c(WheelGuide *, void *);
void FUN_002a2434(WheelGuide *);
void FUN_002a45d8(WheelGuide *);
void FUN_002a4938(void);
int FUN_002b7d10(Ticks *, Ticks *);
int FUN_002b7d18(Ticks *);
int FUN_002b7d20(DateTime *, Ticks *);
static void FUN_001d08f0(...) {}
}

static inline Wheel *Value(Wheel *const &v) { return v; }

/* Runs the wheel for one frame without drawing it. */
static inline void Run(Wheel *self)
{
    FUN_00103128(self);
    FUN_001d43b4(self);
    FUN_001d3564(self);
    FUN_001d31e8(self);
    self->frame++;
}

void *operator new(unsigned);

/* Loads the pictures of the wheel, turns it to the entry of the last visit and opens the page or the dialog that fits the
   scene the player comes from. */
inline Wheel::Wheel()
    : state(0), prevState(0), ticks(0), frame(0), cur(0), nextCur(0), frames(6.0f), menu(0), entering(0)
{
    FUN_001d688c(DAT_003415ac);
    FUN_0019cf80(DAT_00331b84);
    FUN_001d630c(this);
    FUN_00104118(this, DAT_002c6c98, 0);
    FUN_00103540(this, 1000.0f);
    FUN_001037c8(this, 16);
    FUN_00103540(FUN_0008d994(DAT_003386c8), 100000.0f);
    FUN_001037c8(FUN_0008d994(DAT_003386c8), -1);
    FUN_001d62f8(FUN_001026b8(FUN_001d6304(this, DAT_002c6c94, 0), DAT_002c6c88), &backgrounds);
    DAT_0034a12c = FUN_001d9eb0(0) - 1;
    FUN_001d6288(backgrounds, DAT_0034a12c);

    SpriteGroup *icons = FUN_001d6304(this, DAT_002c6c7c, 0);
    panel = (WheelPanel *)icons;
    cursor = FUN_001d6280(icons, DAT_002c6c70);
    FUN_001d6264(&cell, &cursor->color);
    int ball = FUN_0010276c(icons, DAT_002c6c64);
    next = FUN_00102a88(icons, DAT_002eacfc[0], ball);
    front = FUN_00102a88(icons, DAT_002eacfc[1], ball);
    for (int i = 0; i < 6; i++) {
        rects[i] = FUN_001d6280(icons, DAT_002eacfc[i]);
        Rect *place = FUN_001d6280(icons, DAT_002ead14[i]);
        Wheel *w = this;
        w->ringPos[i].x = FUN_001d6240(place);
        w->ringPos[i].y = FUN_001d621c(place);
        w->ringPos[i].scale = FUN_001d6208(place);
        FUN_000ffca4(place);
        ringPos[i].scale /= FUN_001d6208(place);
    }
    caption = FUN_001d6280(icons, DAT_002c6c58);
    centerX = FUN_001d6240(caption);
    centerY = FUN_001d621c(caption);
    first = FUN_001d6200(rects[0]);
    base = FUN_001d6200(rects[1]);
    near.w = FUN_001d6208(rects[0]);
    near.h = FUN_001d61ec(rects[0]);
    far.w = FUN_001d6208(rects[1]);
    far.h = FUN_001d61ec(rects[1]);
    FUN_000114c0(&repeatLeft, 0, 8);
    for (int i = 0; i < 4u; i++) {
        arrow[i] = FUN_001d6280(icons, DAT_002ead6c[i]);
        mark[i] = FUN_00102a88(icons, DAT_002ead6c[i], -1);
        FUN_001d61e4(mark[i]);
        FUN_001d61e4(arrow[i]);
        markPos[i].x = mark[i]->x0;
        markPos[i].y = mark[i]->y0;
        FUN_0027fed8(&arrowCell[i], mark[i], i == 0 || i == 2);
    }
    shade = FUN_001d6280(icons, DAT_002c6c4c);
    shadeY = FUN_001d621c(shade) - ringPos[0].y;
    unk178 = 0.93f;
    w1 = FUN_001d6280(icons, DAT_002c6c44);
    FUN_001d61e4(w1);
    w2 = FUN_001d6280(icons, DAT_002c6c3c);
    FUN_001d61e4(w2);
    Wheel *wheel = this;
    for (int i = 0; i < 9u; i++) {
        const WheelRingPos &at = ringPos[(i + 5) % 6];
        Vec4 key;
        FUN_00054330(&wheel->keys[i], FUN_0006de18(&key, at.x, at.y, 0.0f, at.scale));
    }
    offset = 0.0f;
    goal = 0.0f;
    title = FUN_001d6280(FUN_001d6304(this, DAT_002c6c34, 0), DAT_002c6c2c);
    titleIndex = FUN_001d6200(title);
    letter = FUN_001d6304(this, DAT_002c6c24, 0);
    FUN_002a1d7c(&guide, letter);
    FUN_002a2434(&guide);
    count = 6;
    if (DAT_0034a678.past[0] == 72) {
        cur = 0;
        DAT_0034a104 = 0;
    }
    for (int i = 0; i < DAT_0034a104; i++)
        FUN_001d57f0(this, 2, 0);
    for (int i = 0; i < 6; i++)
        Run(this);
    FUN_001d57f0(this, 3, 0);
    for (int i = 0; i < 30; i++) {
        Run(this);
        if (state == 4)
            break;
    }
    FUN_0001cb88(DAT_0030ebf4);
    void *heap = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, heap, FUN_0001cc54());
    if (DAT_0034a124 != 0) {
        FUN_000104e0(DAT_0034a124);
        DAT_0034a124 = 0;
    }
    void *lobby = FUN_00000bcc(20);
    if (lobby)
        FUN_00232c08(lobby);
    void *holder = FUN_00000bcc(12);
    if (holder)
        FUN_002310d0(holder, 0);
    FUN_001d31d8(this);
    FUN_001d31c8(this);
    FUN_001d31c0(&dialog, &guide);

    int last = 89;
    for (unsigned i = 0; i < 10; i++) {
        if (DAT_0034a678.past[i] != 30 && DAT_0034a678.past[i] != 75) {
            last = DAT_0034a678.past[i];
            break;
        }
    }
    bool fromMatch = false;
    for (int i = 0; i < 10u; i++) {
        if (i > 0 && DAT_0034a678.past[i] == 30)
            break;
        switch (DAT_0034a678.past[i]) {
        case 0:
        case 42:
        case 49:
        case 53:
        case 68:
            fromMatch = true;
            break;
        }
    }
    if (last == 68) {
        FUN_001d0950(this, 1);
        cur = 1;
        FUN_001d091c(&windows);
        FUN_001d08f0(DAT_002c6c04, 0);
        return;
    }
    if (DAT_0034a678.past[0] == 62 || DAT_0034a678.past[0] == 55 || DAT_0034a678.past[0] == 41 || DAT_0034a678.past[1] == 42
        || (DAT_0034a678.past[2] == 42 && DAT_0034a678.past[0] == 75) || DAT_0034a678.past[0] == 43 || DAT_0034a678.past[0] == 57
        || DAT_0034a678.past[0] == 48 || DAT_0034a678.past[1] == 49 || (DAT_0034a678.past[2] == 49 && DAT_0034a678.past[0] == 75)) {
        if (fromMatch)
            FUN_002a1a64(&guide, FUN_0001342c() & 1 ? 23 : 25);
        FUN_001d0950(this, 1);
        FUN_001d0624(&dialog, 2);
        if (DAT_0034a678.past[0] == 43 || DAT_0034a678.past[0] == 57 || DAT_0034a678.past[0] == 48 || DAT_0034a678.past[1] == 49
            || (DAT_0034a678.past[2] == 49 && DAT_0034a678.past[0] == 75))
            FUN_001d0618(&dialog, 1);
        FUN_001d08f0(DAT_002c6be4, 1);
        return;
    }
    if ((unsigned)(DAT_0034a678.past[0] - 63) < 4) {
        FUN_001d0950(this, 1);
        if ((unsigned)(DAT_0034a678.past[1] - 60) < 2) {
            FUN_001d0624(&dialog, 2);
            FUN_001d08f0(DAT_002c6bc4, 2);
            return;
        }
        if (DAT_0034a678.past[1] == 59) {
            cur = 1;
            FUN_001d0610(&windows);
            FUN_001d08f0(DAT_002c6ba4, 3);
            return;
        }
        FUN_0026bf18(&windows, 1);
        FUN_001d08f0(DAT_002c6b84, 4);
        return;
    }
    if (DAT_0034a678.past[0] == 61) {
        cur = 1;
        FUN_001d0950(this, 1);
        if (DAT_00338ac4 != 0 || DAT_0034a678.past[1] == 60) {
            FUN_0026bf18(&windows, 3);
            FUN_001d08f0(DAT_002c6b64, 5);
            return;
        }
        FUN_0026bf18(&windows, 2);
        FUN_001d08f0(DAT_002c6b44, 6);
        return;
    }
    if (DAT_0034a678.past[0] == 67 || DAT_0034a678.past[0] == 78) {
        FUN_001d0950(this, 1);
        FUN_0026bf18(&windows, 1);
        FUN_001d08f0(DAT_002c6b24, 7);
        return;
    }
    if (DAT_0034a678.current == 31) {
        FUN_002a45d8(&guide);
        FUN_001d0950(this, 1);
        FUN_001d0624(&dialog, 7);
        FUN_001d08f0(DAT_002c6b04, 8);
        return;
    }
    if (DAT_0034a678.past[0] == 72) {
        FUN_001d0950(this, 1);
        FUN_001d0624(&dialog, 7);
        FUN_001d08f0(DAT_002c6ae4, 9);
        return;
    }
    if (DAT_0034a678.past[1] == 32) {
        FUN_002a45d8(&guide);
        FUN_001d08f0(DAT_002c6ac4, 10);
        return;
    }
    if (DAT_0034a678.past[0] == 29 || DAT_0034a678.past[0] == 8) {
        if (!FUN_0019d230()) {
            if (DAT_0034a129 == 0) {
                DAT_0034a129 = 1;
                FUN_002a1a64(&guide, 30);
            }
            return;
        }
        if (FUN_0022c928(8) && FUN_0022c988(8)) {
            FUN_002a45d8(&guide);
            return;
        }
        if (DAT_0034a128 == 0) {
            DAT_0034a128 = 1;
            DateTime now;
            Ticks utc;
            Ticks local;
            int hour = 12;
            int err = FUN_002b7d18(&utc);
            if (err != 0) {
                FUN_001d08f0(DAT_002c6a9c, err);
            } else {
                FUN_002b7d10(&utc, &local);
                FUN_002b7d20(&now, &local);
                hour = FUN_001d0608(&now);
            }
            if (hour >= 4 && hour <= 10)
                FUN_002a1a64(&guide, 26);
            else if (hour >= 11 && hour <= 17)
                FUN_002a1a64(&guide, 27);
            else
                FUN_002a1a64(&guide, 28);
        }
    }
}

/* Starts the main menu: loads its layout, sets the wheel up and opens the part that belongs to the scene left behind. */
MenuTask::MenuTask()
{
    vtable = DAT_00309364;
    wheel = 0;
    DAT_0034a120 = this;
    FUN_0001dd24(DAT_002cfc8c);
    FUN_00049094(1);
    FUN_002a4938();
    FUN_00281090(DAT_003386c8->screen);
    DAT_0034a124 = FUN_00010184(64, 0x200000);
    FUN_0001bfb4(DAT_0030ab9c, DAT_0034a124, 0x200000);
    FUN_0001cad0(DAT_0030ebf4, 1, (unsigned char)FUN_0022c988(8) ? DAT_002ead7c : DAT_002ead94);
    FUN_001b2cd0(DAT_0034179c, 0);
    Wheel *made = new Wheel;
    if (made == 0)
        made = Value(made);
    wheel = made;
}
