/* HSTMATCH module=EBOOT.BIN start=0x001d9080 end=0x001d99f8 symbol=FUN_001d9080 lang=c++ rodata=0x002c6a34 */
/* Reconstruction by an AI agent from the disassembly (states as in set_state_switch_001d0624.cpp, rectangle helpers from hst/wheel_slots.h); exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/wheel_slots.h"
#include "hst/text_bank_lookup.h"

struct TitleNode {
    char pad00[0x60];
    float x;               /* 0x60 */
};

struct ChoicePanel {
    virtual void v0();
    virtual void SetVisible(int on);
    char pad04[0xdc - 4];
    int choice;            /* 0xdc */
    char padE0[0xe8 - 0xe0];
    unsigned char decided; /* 0xe8 */
    char padE9;
    unsigned char refused; /* 0xea */
};

struct CaptionBar {
    virtual void v0();
    virtual void v1();
    virtual void Update();
};

struct Lobby {
    char pad00[0xc];
    int state;             /* 0x0c */
};

struct SaveFlags {
    char pad00000[0x86d14];
    signed char seen[1];   /* 0x86d14 one for each opponent */
};

struct Letter;

/* The menu that offers a challenge: two choices that slide in, the lobby behind them and the letter. */
struct ChallengeMenu {
    char pad00[0x54];
    unsigned char active;  /* 0x54 */
    unsigned char chosen;  /* 0x55 */
    char pad56[2];
    ChoicePanel *panel;    /* 0x58 */
    int state;             /* 0x5c */
    int frame;             /* 0x60 */
    char pad64[0x6c - 0x64];
    Rect *item[2];         /* 0x6c */
    short x[2];            /* 0x74 */
    short y[2];            /* 0x78 */
    float scale[2];        /* 0x7c */
    Letter *letter;        /* 0x84 */
};

extern "C" {
extern PadState *DAT_002cfc8c;
extern void *DAT_003386c8;
extern SaveFlags *DAT_003415a8;
extern char DAT_0034179c[];
extern int DAT_0034a120;
extern Lobby *DAT_0034a664;
extern char DAT_0034a678[];
extern void *DAT_0034a820;
CaptionBar *FUN_0008d994(void *);
void FUN_000ffb3c(Rect *, bool);
void FUN_000ffca4(Rect *);
void FUN_00103128(ChallengeMenu *);
void FUN_00103480(ChallengeMenu *);
void FUN_00110a78(CaptionBar *, const char *, int);
TextBank *FUN_0018c9f4(int);
void FUN_001b1c44(void *, int);
void FUN_001d0624(ChallengeMenu *, int);
void FUN_001d1bf0(ChoicePanel *);
void FUN_001d1e6c(ChallengeMenu *, unsigned);
int FUN_001d1ec4(Letter *);
void FUN_001d1ecc(void);
void FUN_001d1f04(ChallengeMenu *);
TitleNode *FUN_001d1f80(ChallengeMenu *, int);
void FUN_001d1f94(Rect *, int);
void FUN_001d2124(ChoicePanel *);
int FUN_001d6240(Rect *);
void FUN_001d9c64(int);
int FUN_0022c1c4(void);
unsigned char FUN_0022c1dc(void);
void FUN_00232ec4(Lobby *);
void FUN_00233518(Lobby *);
void FUN_00234158(void *, int);
void FUN_002932b8(void *, int, float);
int FUN_002a17e0(Letter *);
void FUN_002a1a64(Letter *, int);
int FUN_002a234c(Letter *);
void FUN_002a2378(Letter *);
void FUN_002a23a8(Letter *);
void FUN_002a44f0(Letter *);
void FUN_002a4558(Letter *);
void FUN_002a45d8(Letter *);
float fabsf(float);
}

/* Entry action of a state (set_state_switch_001d0624.cpp has the whole list). */
static inline void SetState(ChallengeMenu *self, int state)
{
    self->state = state;
    switch (state) {
    case 2:
        FUN_001d2124(self->panel);
        self->chosen = 0;
        FUN_001d1f04(self);
        break;
    case 3:
        FUN_001b1c44(DAT_0034179c, 3);
        FUN_001d1ecc();
        FUN_002a44f0(self->letter);
        break;
    case 5:
        FUN_001d1ecc();
        FUN_002a4558(self->letter);
        break;
    case 4:
        FUN_001b1c44(DAT_0034179c, 3);
    case 6:
        self->chosen = 1;
        self->frame = 0;
        FUN_001d9c64(DAT_0034a120);
        if (FUN_001d1ec4(self->letter) != 1)
            FUN_002a1a64(self->letter, 24);
        if (self->state == 6) {
            FUN_001d1bf0(self->panel);
            FUN_001d1e6c(self, 0);
        }
        break;
    case 7:
        FUN_001d1ecc();
        self->chosen = 1;
        FUN_00232ec4(DAT_0034a664);
        if (!FUN_0022c1dc())
            FUN_002a45d8(self->letter);
        break;
    }
}

static inline bool IsOver(int state) { return state == 6 || state == 7; }
static inline unsigned char Released(const PadState *pad) { return !pad->byte8b.st2; }

static inline void Approach(float &value, float goal, float speed)
{
    value += speed * (goal - value);
}

static inline void Scale(Rect *r, float s)
{
    r->x0 = (short)(int)(r->x0 * s);
    r->x1 = (short)(int)(r->x1 * s);
    r->y0 = (short)(int)(r->y0 * s);
    r->y1 = (short)(int)(r->y1 * s);
}

/* One frame of the menu. */
extern "C" void FUN_001d9080(ChallengeMenu *self)
{
    if (!self->active)
        return;
    if ((self->state == 7 && FUN_002a234c(self->letter)) || self->state == 8)
        return;
    if (self->state == 7) {
        FUN_00233518(DAT_0034a664);
        if (!FUN_002a234c(self->letter) && self->state != 8)
            FUN_002a2378(self->letter);
        int lobby = DAT_0034a664->state;
        if (lobby == 9) {
            SetState(self, 2);
            FUN_002a23a8(self->letter);
        } else if (IsOver(lobby)) {
            int who = FUN_0022c1c4();
            if (FUN_0022c1dc()) {
                SetState(self, 6);
            } else if (DAT_003415a8->seen[who] == 0) {
                DAT_003415a8->seen[who] = 1;
                SetState(self, 5);
            } else {
                SetState(self, 6);
            }
            FUN_002a23a8(self->letter);
        }
        return;
    }
    FUN_00103128(self);
    int choice = self->panel->choice;
    switch (self->state) {
    case 0: {
        float x = FUN_001d1f80(self, 0)->x;
        x += 0.5f * -x;
        FUN_001d1f80(self, 0)->x = x;
        FUN_00103480(self);
        if (fabsf(x) < 16.0f)
            FUN_001d0624(self, 1);
        break;
    }
    case 1: {
        short at = FUN_001d6240(self->item[1]);
        short step = (short)(int)(0.5f * (float)(self->x[1] - at));
        int next;
        if (step <= 0)
            next = (short)(at + 1);
        else
            next = (short)(at + step);
        FUN_001d1f94(self->item[1], next);
        float x = FUN_001d1f80(self, 0)->x;
        x += 0.5f * -x;
        if (fabsf(x) < 1.0f)
            x = 0.0f;
        FUN_001d1f80(self, 0)->x = x;
        FUN_00103480(self);
        if (self->x[1] - (short)next <= 0)
            FUN_001d0624(self, 2);
        break;
    }
    case 2:
        if (!self->panel->refused && self->panel->decided) {
            if (choice == 0)
                SetState(self, 3);
            else if (choice == 1)
                SetState(self, 4);
            self->panel->decided = 0;
        } else if (!self->panel->refused && Released(DAT_002cfc8c)) {
            self->active = 0;
        } else if (self->panel->refused) {
            FUN_001b1c44(DAT_0034179c, 1);
        }
        break;
    case 3:
        self->panel->SetVisible(1);
        if (!FUN_002a17e0(self->letter) && !FUN_002a234c(self->letter))
            SetState(self, 7);
        break;
    case 4:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_000ffb3c(self->item[i], i != 1);
        if (self->frame >= 40)
            FUN_00234158(DAT_0034a678, 43);
        break;
    case 5:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_000ffb3c(self->item[i], i != 0);
        if (!FUN_002a17e0(self->letter))
            SetState(self, 6);
        break;
    case 6:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_000ffb3c(self->item[i], i != 0);
        if (self->frame == 39) {
            if (DAT_0034a820 != 0)
                FUN_002932b8(DAT_0034a820, 1, 65535.0f);
        }
        if (self->frame >= 40)
            FUN_00234158(DAT_0034a678, 76);
        break;
    case 7:
        break;
    }
    if (self->state != 0 && self->state != 1) {
        for (int i = 0; i < 2u; i++) {
            FUN_000ffca4(self->item[i]);
            Approach(self->scale[i], i == choice ? 1.0f : 0.85f, 0.7f);
            Scale(self->item[i], self->scale[i]);
            CenterAt(self->item[i], self->x[i], self->y[i]);
        }
    }
    const char *text = TextGet(FUN_0018c9f4(18), 1, choice);
    FUN_00110a78(FUN_0008d994(DAT_003386c8), text, 0);
    FUN_0008d994(DAT_003386c8)->Update();
    self->frame++;
}
