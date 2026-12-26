/* HSTMATCH module=EBOOT.BIN start=0x001d6dcc end=0x001d764c symbol=FUN_001d6dcc lang=c++ rodata=0x002c6974 */
/* Reconstruction by an AI agent from the disassembly (layout from hst/wheel_slots.h, states as in wheel_change_state_001d57f0.cpp); exact match verified; names and types await human review. */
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
extern const char DAT_002c6f10[];   /* "ERROR: MainMenu::Resource::ActionState():%d: unknown state.\n" */
extern const unsigned DAT_002eaca4; /* 0 */
extern const unsigned DAT_002eaca8; /* 255 */
extern void *DAT_003386c8;
extern int DAT_0034a120;
extern int DAT_0034a65c;
extern char DAT_0034a678[];
extern Transition *DAT_0034b328;
CaptionBar *FUN_0008d994(void *);
void FUN_000ffb3c(Rect *, bool);
void FUN_000ffb8c(Rect *, int);
void FUN_000ffca4(Rect *);
void FUN_00103128(Wheel *);
void FUN_00103480(CaptionBar *);
void FUN_00103628(CaptionBar *, bool);
void FUN_00110a78(CaptionBar *, const char *, int);
void FUN_00114fb8(Rect *);
TextBank *FUN_0018c9f4(int);
void FUN_001d08f0(...);
void FUN_001d1ecc(void);
void FUN_001d1fe0(Wheel *);
void FUN_001d2088(Wheel *);
void FUN_001d2138(Wheel *);
void FUN_001d4058(Rect *, Rect *);
void FUN_001d4088(Rect *, float, float);
void FUN_001d4310(Rect *, int, int);
void FUN_001d57f0(Wheel *, int, int);
void FUN_001d61e4(Rect *);
int FUN_001d621c(Rect *);
int FUN_001d6240(Rect *);
void FUN_001d764c(Rect *, short, short);
unsigned FUN_001d76a0(const unsigned &, const unsigned &, const unsigned &);
void FUN_001d7690(Rect *, int);
float FUN_001d76d8(int, int);
void FUN_001d7734(Wheel *);
void FUN_001d7a14(Wheel *, Rect **);
void FUN_001d806c(Wheel *, Rect **);
void FUN_001d877c(Wheel *, Rect **, int);
void FUN_001d8854(Wheel *, Rect **);
int FUN_001d9038(int);
unsigned char FUN_001d9048(WheelWindows *);
int FUN_001d9050(float, float);
WheelGuide *FUN_001d9cc4(int);
void FUN_00231280(int);
void FUN_00234158(void *, int);
void FUN_0023466c(void *);
void FUN_0026c47c(WheelWindows *);
void FUN_0027fc70(Sub *, Rect *, int);
void FUN_0027ffa0(WheelArrow *, float);
int FUN_0029e0f0(Transition *);
int FUN_002a17e0(WheelGuide *);
int FUN_002a1828(WheelGuide *);
void FUN_002a2694(WheelGuide *);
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
extern "C" void FUN_001d6dcc(Wheel *self)
{
    if (DAT_0034b328 != 0 && FUN_0029e0f0(DAT_0034b328)) {
        FUN_0026c47c(&self->windows);
        return;
    }
    FUN_0026c47c(&self->windows);
    self->dialog.Update();
    if (self->menu == 3)
        FUN_00231280(DAT_0034a65c);
    FUN_00103128(self);
    FUN_001d2138(self);
    switch (self->state) {
    case 1:
    case 2:
        FUN_001d1fe0(self);
        if (FUN_001d9050(self->goal, self->offset)) {
            FUN_001d2088(self);
            FUN_001d57f0(self, 0, 1);
        }
        break;
    case 5:
        if (self->menu == 1) {
            if (!self->dialog.IsOpen())
                FUN_001d57f0(self, 0, 0);
        } else if (self->menu == 2) {
            if (!FUN_001d9048(&self->windows))
                FUN_001d57f0(self, 0, 0);
        } else if (self->menu == 3) {
            if (FUN_001d9038(DAT_0034a65c)) {
                FUN_001d1ecc();
                FUN_001d57f0(self, 0, 0);
            }
        } else if (self->frame >= 40) {
            switch (self->cur) {
            case 0:
                FUN_00234158(DAT_0034a678, 85);
                break;
            case 1:
                FUN_00234158(DAT_0034a678, 1);
                break;
            case 2:
                FUN_00234158(DAT_0034a678, 70);
                break;
            case 3:
                if (self->menu == 4)
                    FUN_00234158(DAT_0034a678, 72);
                else
                    FUN_00234158(DAT_0034a678, 71);
                break;
            case 4:
                FUN_00234158(DAT_0034a678, 73);
                break;
            case 5:
                FUN_00234158(DAT_0034a678, 77);
                break;
            }
        }
        break;
    case 6:
        if (self->frame >= 40)
            FUN_0023466c(DAT_0034a678);
        break;
    case 7:
        if (!FUN_002a17e0(FUN_001d9cc4(DAT_0034a120)))
            FUN_001d57f0(self, 5, 0);
        break;
    case 0:
    case 3:
    case 4:
        break;
    default:
        FUN_001d08f0(DAT_002c6f10, self->state);
        break;
    }
    int idle = (unsigned char)FUN_002a17e0(&self->guide);
    FUN_001d61e4(self->cursor);
    switch (self->state) {
    case 3:
        FUN_001d8854(self, self->rects);
        FUN_001d877c(self, self->rects, 0);
        break;
    case 4:
        if (!idle || FUN_002a1828(&self->guide)) {
            FUN_001d806c(self, self->rects);
            FUN_001d877c(self, self->rects, 0);
        }
        break;
    default:
        FUN_001d877c(self, self->rects, 1);
        FUN_001d7a14(self, self->rects);
        if (self->state == 0) {
            FUN_001d4058(self->cursor, self->rects[0]);
            self->cell.Step(self->cursor, 1);
            FUN_00114fb8(self->cursor);
        }
        break;
    }
    FUN_001d7734(self);
    self->panel->SetIdle(idle);
    FUN_000ffb8c(self->caption, idle);
    FUN_000ffb8c(self->next, idle);
    FUN_000ffb8c(self->front, idle);
    float pulse = 1.0f;
    if (self->frame >= 5)
        pulse += 0.075f * FUN_001d76d8(self->frame - 5, 20);
    unsigned alpha = ((self->shade->color >> 24) & 0xff) + 112;
    SetAlpha(self->shade, FUN_001d76a0(alpha, DAT_002eaca4, DAT_002eaca8));
    if (self->state == 0) {
        Approach(self->unk178, 0.93f);
        self->unk178 *= pulse;
    } else {
        self->unk178 = 0.93f;
    }
    FUN_001d7690(self->shade, self->cur);
    FUN_000ffca4(self->shade);
    FUN_001d4088(self->shade, self->unk178, self->unk178);
    int x = FUN_001d6240(self->rects[0]);
    short y = FUN_001d621c(self->rects[0]);
    FUN_001d4310(self->shade, x, (short)(self->shadeY + y));
    bool show = false;
    if (self->state == 0 || (self->state == 5 && self->menu == 0) || (self->state == 3 && self->entering))
        show = true;
    FUN_000ffb3c(self->shade, !show);
    FUN_0027fc70(&self->markPhase[0], self->mark[0], 1);
    FUN_0027fc70(&self->markPhase[1], self->mark[1], 1);
    switch (self->state) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        for (unsigned i = 0; i < 4; i++)
            FUN_001d61e4(self->mark[i]);
        break;
    default:
        for (unsigned i = 0; i < 4; i++) {
            FUN_001d764c(self->mark[i], self->markPos[i].x, self->markPos[i].y);
            FUN_00114fb8(self->mark[i]);
            FUN_0027ffa0(&self->arrowCell[i], 1.0f);
            FUN_0027ffa0(&self->arrowCell[i], 1.0f);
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
    FUN_002a2694(&self->guide);
    CaptionBar *bar = FUN_0008d994(DAT_003386c8);
    float goal = FUN_002a17e0(&self->guide) && !FUN_002a1828(&self->guide) ? 24.0f : 0.0f;
    Approach(bar->root->node->x, goal);
    FUN_00103480(bar);
    int away = (unsigned char)(goal > 23.0f);
    if (self->menu == 0) {
        TextBank *bank = FUN_0018c9f4(18);
        FUN_00110a78(bar, TextGet(bank, 0, self->cur), away);
        FUN_00103628(bar, false);
        bar->Update();
    }
    self->ticks++;
    self->frame++;
}
