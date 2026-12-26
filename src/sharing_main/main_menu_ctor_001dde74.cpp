/* HSTMATCH module=hstp_trans_main.prx start=0x001dde74 end=0x001de6bc symbol=__ct__8MenuTaskFv lang=c++ */
/* Reconstruction by an AI agent: port of main_menu_ctor_001cf798.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the pointers w and wheel beside this, which make MWCC keep the byte offsets and the row pointer of the table loops. */
#include "hst/wheel_slots.h"

struct TaskBase;
extern "C" void FUN_0001ec44(TaskBase *);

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
    TaskBase() { FUN_0001ec44(this); }
};

struct MenuTask : TaskBase {
    Wheel *wheel;                       /* 0x3c */
    MenuTask();
};

struct SpriteGroup;
struct Ticks { unsigned lo, hi; };
struct DateTime { unsigned short part[8]; };

extern "C" {
extern const char DAT_003b2630[];       /* functions of the task */
extern void *DAT_003751d4;
extern MenuGame *DAT_003e1a08;
extern MenuTask *DAT_003f3458;
extern void *DAT_003f345c;
extern int DAT_003f3464;
extern int DAT_003f343c;
extern SceneHistory DAT_003f39a8;
extern char DAT_003b3e6c[];
extern char DAT_003b7ebc[];
extern char DAT_003eaad8[];
extern void *DAT_003ea8ec;
extern void *DAT_003daec4;
extern const char DAT_00392b90[];       /* "menu/105_main_menu_1.xb" */
extern const char DAT_00392ba8[];       /* "menu/105_main_menu_0.xb" */
extern const char *const DAT_00392b10[6];     /* the names of the six pictures */
extern const char *const DAT_00392b28[6];     /* the names of the six places */
extern const char *const DAT_00392b80[4];     /* the names of the four arrows */
extern const char DAT_002d707c[];       /* "data/menu/mainmenu/mainmenu.lay" */
extern const char DAT_002d7078[];       /* "bg" */
extern const char DAT_002d706c[];       /* "court_bg0" */
extern const char DAT_002d7060[];       /* "ringicon" */
extern const char DAT_002d7054[];       /* "icon_light0" */
extern const char DAT_002d7048[];       /* "tennisball0" */
extern const char DAT_002d703c[];       /* "tennisball0" */
extern const char DAT_002d7030[];       /* "i_title0" */
extern const char DAT_002d7028[];       /* "new0" */
extern const char DAT_002d7020[];       /* "l_comp0" */
extern const char DAT_002d7018[];       /* "title" */
extern const char DAT_002d7010[];       /* "title0" */
extern const char DAT_002d7008[];       /* "letter" */

void *FUN_00000bcc(unsigned);
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void FUN_000114c0(void *, int, unsigned);
void FUN_0001bb2c(void *, void *, unsigned);
void FUN_0001c684(void *, int, const char *);
void FUN_0001c73c(void *);
void *FUN_0001c848(void);
unsigned FUN_0001c8a0(void);
void FUN_0001d970(void *);
void FUN_00048e38(int);
void FUN_00054e7c(Vec4 *, const Vec4 *);
Vec4 *FUN_0006f4b4(Vec4 *, float, float, float, float);
void *FUN_0008f170(MenuGame *);
void FUN_001055d8(Rect *);
SpriteGroup *FUN_00108124(SpriteGroup *, const char *);
int FUN_001081d8(SpriteGroup *, const char *);
Rect *FUN_0010838c(SpriteGroup *, const char *, int);
void FUN_00108a2c(Wheel *);
void FUN_00108e6c(void *, float);
void FUN_001090f4(void *, short);
void FUN_00109a44(Wheel *, const char *, void *);
void FUN_001aa4bc(void *);
void FUN_001c0e00(void *, int);
void FUN_001de728(Wheel *, int);
void FUN_001e0fc4(WheelDialog *, WheelGuide *);
void FUN_001e0fcc(Wheel *);
void FUN_001e0fdc(Wheel *);
void FUN_001e0fec(Wheel *);
void FUN_001e1368(Wheel *);
void FUN_001e21b8(Wheel *);
void FUN_001e35f4(Wheel *, int, int);
void FUN_001e3fe8(Rect *);
int FUN_0011bed8(const Rect *);
int FUN_001e3ff0(const Rect *);
short FUN_001e3ff8(const Rect *);
short FUN_001e400c(const Rect *);
short FUN_001e4030(const Rect *);
void FUN_001e4054(WheelCell *, unsigned *);
Rect *FUN_001e4070(SpriteGroup *, const char *);
void FUN_001e4078(void *, int);
void FUN_001e40e8(SpriteGroup *, void **);
SpriteGroup *FUN_001e40f4(Wheel *, const char *, int);
void FUN_001e40fc(Wheel *);
void FUN_001e467c(void *);
int FUN_001e7f94(int);
int FUN_0023c5e0(int);
void FUN_002411d0(void *, int);
void FUN_00242d08(void *);
void FUN_0027cef0(WheelWindows *, int);
void FUN_0029134c(WheelArrow *, Rect *, bool);
void FUN_00292408(void *);
void FUN_002b1188(WheelGuide *, void *);
void FUN_002b17cc(WheelGuide *);
void FUN_002b40c8(void);
}

/* Runs the wheel for one frame without drawing it. */
static inline void Run(Wheel *self)
{
    FUN_00108a2c(self);
    FUN_001e21b8(self);
    FUN_001e1368(self);
    FUN_001e0fec(self);
    self->frame++;
}

void *operator new(unsigned);

/* Loads the pictures of the wheel, turns it to the entry of the last visit and opens the window of the second entry. */
inline Wheel::Wheel()
    : state(0), prevState(0), ticks(0), frame(0), cur(0), nextCur(0), frames(6.0f), menu(0), entering(0)
{
    FUN_001e467c(DAT_003ea8ec);
    FUN_001aa4bc(DAT_003daec4);
    FUN_001e40fc(this);
    FUN_00109a44(this, DAT_002d707c, 0);
    FUN_00108e6c(this, 1000.0f);
    FUN_001090f4(this, 16);
    FUN_00108e6c(FUN_0008f170(DAT_003e1a08), 100000.0f);
    FUN_001090f4(FUN_0008f170(DAT_003e1a08), -1);
    FUN_001e40e8(FUN_00108124(FUN_001e40f4(this, DAT_002d7078, 0), DAT_002d706c), &backgrounds);
    DAT_003f3464 = FUN_001e7f94(0) - 1;
    FUN_001e4078(backgrounds, DAT_003f3464);

    SpriteGroup *icons = FUN_001e40f4(this, DAT_002d7060, 0);
    panel = (WheelPanel *)icons;
    cursor = FUN_001e4070(icons, DAT_002d7054);
    FUN_001e4054(&cell, &cursor->color);
    int ball = FUN_001081d8(icons, DAT_002d7048);
    next = FUN_0010838c(icons, DAT_00392b10[0], ball);
    front = FUN_0010838c(icons, DAT_00392b10[1], ball);
    for (int i = 0; i < 6; i++) {
        rects[i] = FUN_001e4070(icons, DAT_00392b10[i]);
        Rect *place = FUN_001e4070(icons, DAT_00392b28[i]);
        Wheel *w = this;
        w->ringPos[i].x = FUN_001e4030(place);
        w->ringPos[i].y = FUN_001e400c(place);
        w->ringPos[i].scale = FUN_001e3ff8(place);
        FUN_001055d8(place);
        ringPos[i].scale /= FUN_001e3ff8(place);
    }
    caption = FUN_001e4070(icons, DAT_002d703c);
    centerX = FUN_001e4030(caption);
    centerY = FUN_001e400c(caption);
    first = FUN_001e3ff0(rects[0]);
    base = FUN_001e3ff0(rects[1]);
    near.w = FUN_001e3ff8(rects[0]);
    near.h = FUN_0011bed8(rects[0]);
    far.w = FUN_001e3ff8(rects[1]);
    far.h = FUN_0011bed8(rects[1]);
    FUN_000114c0(&repeatLeft, 0, 8);
    for (int i = 0; i < 4u; i++) {
        arrow[i] = FUN_001e4070(icons, DAT_00392b80[i]);
        mark[i] = FUN_0010838c(icons, DAT_00392b80[i], -1);
        FUN_001e3fe8(mark[i]);
        FUN_001e3fe8(arrow[i]);
        markPos[i].x = mark[i]->x0;
        markPos[i].y = mark[i]->y0;
        FUN_0029134c(&arrowCell[i], mark[i], i == 0 || i == 2);
    }
    shade = FUN_001e4070(icons, DAT_002d7030);
    shadeY = FUN_001e400c(shade) - ringPos[0].y;
    unk178 = 0.93f;
    w1 = FUN_001e4070(icons, DAT_002d7028);
    FUN_001e3fe8(w1);
    w2 = FUN_001e4070(icons, DAT_002d7020);
    FUN_001e3fe8(w2);
    Wheel *wheel = this;
    for (int i = 0; i < 9u; i++) {
        const WheelRingPos &at = ringPos[(i + 5) % 6];
        Vec4 key;
        FUN_00054e7c(&wheel->keys[i], FUN_0006f4b4(&key, at.x, at.y, 0.0f, at.scale));
    }
    offset = 0.0f;
    goal = 0.0f;
    title = FUN_001e4070(FUN_001e40f4(this, DAT_002d7018, 0), DAT_002d7010);
    titleIndex = FUN_001e3ff0(title);
    letter = FUN_001e40f4(this, DAT_002d7008, 0);
    FUN_002b1188(&guide, letter);
    FUN_002b17cc(&guide);
    count = 6;
    if (DAT_003f39a8.past[0] == 72) {
        cur = 0;
        DAT_003f343c = 0;
    }
    for (int i = 0; i < DAT_003f343c; i++)
        FUN_001e35f4(this, 2, 0);
    for (int i = 0; i < 6; i++)
        Run(this);
    FUN_001e35f4(this, 3, 0);
    for (int i = 0; i < 30; i++) {
        Run(this);
        if (state == 4)
            break;
    }
    FUN_0001c73c(DAT_003b7ebc);
    void *heap = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, heap, FUN_0001c8a0());
    if (DAT_003f345c != 0) {
        FUN_000104e0(DAT_003f345c);
        DAT_003f345c = 0;
    }
    void *lobby = FUN_00000bcc(20);
    if (lobby)
        FUN_00242d08(lobby);
    void *holder = FUN_00000bcc(12);
    if (holder)
        FUN_002411d0(holder, 0);
    FUN_001e0fdc(this);
    FUN_001e0fcc(this);
    FUN_001e0fc4(&dialog, &guide);
    cur = 1;
    FUN_001de728(this, 1);
    FUN_0027cef0(&windows, 3);
}

/* Starts the main menu: loads its layout, sets the wheel up and opens the part that belongs to the scene left behind. */
MenuTask::MenuTask()
{
    vtable = DAT_003b2630;
    wheel = 0;
    DAT_003f3458 = this;
    FUN_0001d970(DAT_003751d4);
    FUN_00048e38(1);
    FUN_002b40c8();
    FUN_00292408(DAT_003e1a08->screen);
    DAT_003f345c = FUN_00010184(64, 0x200000);
    FUN_0001bb2c(DAT_003b3e6c, DAT_003f345c, 0x200000);
    FUN_0001c684(DAT_003b7ebc, 1, (unsigned char)FUN_0023c5e0(8) ? DAT_00392b90 : DAT_00392ba8);
    FUN_001c0e00(DAT_003eaad8, 0);
    wheel = new Wheel;
}
