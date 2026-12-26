/* HSTMATCH module=hstp_trans_main.prx start=0x001e4bbc end=0x001e543c symbol=FUN_001e4bbc lang=c++ rodata=0x002d6ebc */
/* Reconstruction by an AI agent: port of main_menu_update_001d6dcc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/wheel_slots.h"
#include "hst/text_bank_lookup.h"

struct CaptionNode {
    char pad00[0x64];
    float x;               /* 0x64 */
};

struct CaptionRoot {
    CaptionNode *node;     /* 0x00 */
};

/* The line of text that names the entry in front. */
struct CaptionBar {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    CaptionRoot *root;     /* 0x04 */
};

struct Transition;

extern "C" {
extern const char DAT_002d72f4[];   /* "ERROR: MainMenu::Resource::ActionState():%d: unknown state.\n" */
extern const unsigned DAT_00392ab8; /* 0 */
extern const unsigned DAT_00392abc; /* 255 */
extern void *DAT_003e1a08;
extern int DAT_003f3458;
extern int DAT_003f398c;
extern char DAT_003f39a8[];
extern Transition *DAT_003f4668;
CaptionBar *FUN_0008f170(void *);
void FUN_00105470(Rect *, bool);
void FUN_001054c0(Rect *, int);
void FUN_001055d8(Rect *);
void FUN_00108a2c(Wheel *);
void FUN_00108dac(CaptionBar *);
void FUN_00108f54(CaptionBar *, bool);
void FUN_0011988c(CaptionBar *, const char *, int);
void FUN_0011fc80(Rect *);
TextBank *FUN_001991d4(int);
void FUN_001df9b4(...);
void FUN_001dfcd0(void);
void FUN_001dfde4(Wheel *);
void FUN_001dfe8c(Wheel *);
void FUN_001dff3c(Wheel *);
void FUN_001e1e5c(Rect *, Rect *);
void FUN_001e1e8c(Rect *, float, float);
void FUN_001e2114(Rect *, int, int);
void FUN_001e35f4(Wheel *, int, int);
void FUN_001e3fe8(Rect *);
int FUN_001e400c(Rect *);
int FUN_001e4030(Rect *);
void FUN_0011be94(Rect *, short, short);
unsigned FUN_001e544c(const unsigned &, const unsigned &, const unsigned &);
void FUN_001e543c(Rect *, int);
float FUN_001e5484(int, int);
void FUN_001e54e0(Wheel *);
void FUN_001e57c0(Wheel *, Rect **);
void FUN_001e5e18(Wheel *, Rect **);
void FUN_001e6528(Wheel *, Rect **, int);
void FUN_001e6600(Wheel *, Rect **);
int FUN_001e6de4(int);
unsigned char FUN_001e6df4(WheelWindows *);
int FUN_001e6dfc(float, float);
WheelGuide *FUN_001e7d7c(int);
void FUN_00241380(int);
void FUN_00244258(void *, int);
void FUN_0024476c(void *);
void FUN_0027d478(WheelWindows *);
void FUN_002910e4(Sub *, Rect *, int);
void FUN_00291414(WheelArrow *, float);
int FUN_002ad26c(Transition *);
int FUN_002b0bec(WheelGuide *);
int FUN_002b0c34(WheelGuide *);
void FUN_002b1b64(WheelGuide *);
}

static inline void SetAlpha(Rect *r, unsigned alpha)
{
    r->color = (r->color & 0xffffff) | ((alpha & 0xff) << 24);
}

static inline void Approach(float &value, float goal)
{
    value += 0.7f * (goal - value);
}

/* One frame of the main menu: the action of its state, then the entries on the wheel, the marks and the caption. */
extern "C" void FUN_001e4bbc(Wheel *self)
{
    if (DAT_003f4668 != 0 && FUN_002ad26c(DAT_003f4668)) {
        FUN_0027d478(&self->windows);
        return;
    }
    FUN_0027d478(&self->windows);
    self->dialog.Update();
    if (self->menu == 3)
        FUN_00241380(DAT_003f398c);
    FUN_00108a2c(self);
    FUN_001dff3c(self);
    switch (self->state) {
    case 1:
    case 2:
        FUN_001dfde4(self);
        if (FUN_001e6dfc(self->goal, self->offset)) {
            FUN_001dfe8c(self);
            FUN_001e35f4(self, 0, 1);
        }
        break;
    case 5:
        if (self->menu == 1) {
            if (!self->dialog.IsOpen())
                FUN_001e35f4(self, 0, 0);
        } else if (self->menu == 2) {
            if (!FUN_001e6df4(&self->windows))
                FUN_001e35f4(self, 0, 0);
        } else if (self->menu == 3) {
            if (FUN_001e6de4(DAT_003f398c)) {
                FUN_001dfcd0();
                FUN_001e35f4(self, 0, 0);
            }
        } else if (self->frame >= 40) {
            switch (self->cur) {
            case 0:
                FUN_00244258(DAT_003f39a8, 85);
                break;
            case 1:
                FUN_00244258(DAT_003f39a8, 1);
                break;
            case 2:
                FUN_00244258(DAT_003f39a8, 70);
                break;
            case 3:
                if (self->menu == 4)
                    FUN_00244258(DAT_003f39a8, 72);
                else
                    FUN_00244258(DAT_003f39a8, 71);
                break;
            case 4:
                FUN_00244258(DAT_003f39a8, 73);
                break;
            case 5:
                FUN_00244258(DAT_003f39a8, 77);
                break;
            }
        }
        break;
    case 6:
        if (self->frame >= 40)
            FUN_0024476c(DAT_003f39a8);
        break;
    case 7:
        if (!FUN_002b0bec(FUN_001e7d7c(DAT_003f3458)))
            FUN_001e35f4(self, 5, 0);
        break;
    case 0:
    case 3:
    case 4:
        break;
    default:
        FUN_001df9b4(DAT_002d72f4, self->state);
        break;
    }
    int idle = (unsigned char)FUN_002b0bec(&self->guide);
    FUN_001e3fe8(self->cursor);
    switch (self->state) {
    case 3:
        FUN_001e6600(self, self->rects);
        FUN_001e6528(self, self->rects, 0);
        break;
    case 4:
        if (!idle || FUN_002b0c34(&self->guide)) {
            FUN_001e5e18(self, self->rects);
            FUN_001e6528(self, self->rects, 0);
        }
        break;
    default:
        FUN_001e6528(self, self->rects, 1);
        FUN_001e57c0(self, self->rects);
        if (self->state == 0) {
            FUN_001e1e5c(self->cursor, self->rects[0]);
            self->cell.Step(self->cursor, 1);
            FUN_0011fc80(self->cursor);
        }
        break;
    }
    FUN_001e54e0(self);
    self->panel->SetIdle(idle);
    FUN_001054c0(self->caption, idle);
    FUN_001054c0(self->next, idle);
    FUN_001054c0(self->front, idle);
    float pulse = 1.0f;
    if (self->frame >= 5)
        pulse += 0.075f * FUN_001e5484(self->frame - 5, 20);
    unsigned alpha = ((self->shade->color >> 24) & 0xff) + 112;
    SetAlpha(self->shade, FUN_001e544c(alpha, DAT_00392ab8, DAT_00392abc));
    if (self->state == 0) {
        Approach(self->unk178, 0.93f);
        self->unk178 *= pulse;
    } else {
        self->unk178 = 0.93f;
    }
    FUN_001e543c(self->shade, self->cur);
    FUN_001055d8(self->shade);
    FUN_001e1e8c(self->shade, self->unk178, self->unk178);
    int x = FUN_001e4030(self->rects[0]);
    short y = FUN_001e400c(self->rects[0]);
    FUN_001e2114(self->shade, x, (short)(self->shadeY + y));
    bool show = false;
    if (self->state == 0 || (self->state == 5 && self->menu == 0) || (self->state == 3 && self->entering))
        show = true;
    FUN_00105470(self->shade, !show);
    FUN_002910e4(&self->markPhase[0], self->mark[0], 1);
    FUN_002910e4(&self->markPhase[1], self->mark[1], 1);
    switch (self->state) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        for (unsigned i = 0; i < 4; i++)
            FUN_001e3fe8(self->mark[i]);
        break;
    default:
        for (unsigned i = 0; i < 4; i++) {
            FUN_0011be94(self->mark[i], self->markPos[i].x, self->markPos[i].y);
            FUN_0011fc80(self->mark[i]);
            FUN_00291414(&self->arrowCell[i], 1.0f);
            FUN_00291414(&self->arrowCell[i], 1.0f);
            if (self->state == 2) {
                SetAlpha(self->mark[0], 0);
                SetAlpha(self->mark[1], 255);
            } else if (self->state == 1) {
                SetAlpha(self->mark[0], 255);
                SetAlpha(self->mark[1], 0);
            }
        }
        break;
    }
    FUN_002b1b64(&self->guide);
    CaptionBar *bar = FUN_0008f170(DAT_003e1a08);
    float goal = FUN_002b0bec(&self->guide) && !FUN_002b0c34(&self->guide) ? 24.0f : 0.0f;
    Approach(bar->root->node->x, goal);
    FUN_00108dac(bar);
    int away = (unsigned char)(goal > 23.0f);
    if (self->menu == 0) {
        TextBank *bank = FUN_001991d4(18);
        FUN_0011988c(bar, TextGet(bank, 0, self->cur), away);
        FUN_00108f54(bar, false);
        bar->Update();
    }
    self->ticks++;
    self->frame++;
}
