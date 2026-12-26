/* HSTMATCH module=hstp_trans_main.prx start=0x001e6e2c end=0x001e77e4 symbol=FUN_001e6e2c lang=c++ rodata=0x002d6f7c */
/* Reconstruction by an AI agent: port of challenge_menu_update_001d9080.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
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

extern const char DAT_002d73b4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002d7394[];   /* "lobby_id >= 0 && lobby_id < 10" */
extern const char DAT_002d7384[];   /* "main_menu.cpp" */

extern "C" {
extern PadState *DAT_003751d4;
extern void *DAT_003e1a08;
extern SaveFlags *DAT_003ea8e8;
extern char DAT_003eaad8[];
extern int DAT_003f3458;
extern Lobby *DAT_003f3994;
extern char DAT_003f39a8[];
extern void *DAT_003f3b50;
CaptionBar *FUN_0008f170(void *);
void FUN_00105470(Rect *, bool);
void FUN_001055d8(Rect *);
void FUN_00108a2c(ChallengeMenu *);
void FUN_00108dac(ChallengeMenu *);
void FUN_0011988c(CaptionBar *, const char *, int);
TextBank *FUN_001991d4(int);
void FUN_001bfc3c(void *, int);
void FUN_001e77e4(ChallengeMenu *, int);
void FUN_001df9f4(ChoicePanel *);
void FUN_001dfc70(ChallengeMenu *, unsigned);
int FUN_001dfcc8(Letter *);
void FUN_001dfcd0(void);
void FUN_001dfd08(ChallengeMenu *);
TitleNode *FUN_001dfd84(ChallengeMenu *, int);
void FUN_001dfd98(Rect *, int);
void FUN_001dff28(ChoicePanel *);
int FUN_001e4030(Rect *);
void FUN_001e7d1c(int);
int FUN_0023bc78(void);
unsigned char FUN_0023bc90(void);
void FUN_001df9b4(const char *fmt, const char *expr, const char *file, int line);
void FUN_00242fc4(Lobby *);
void FUN_00243618(Lobby *);
void FUN_00244258(void *, int);
void FUN_002a48c4(void *, int, float);
int FUN_002b0bec(Letter *);
void FUN_002b0e70(Letter *, int);
int FUN_002b16e4(Letter *);
void FUN_002b1710(Letter *);
void FUN_002b1740(Letter *);
void FUN_002b3c08(Letter *);
void FUN_002b3c70(Letter *);
void FUN_002b3d2c(Letter *);
float fabsf(float);
}

/* Entry action of a state (set_state_switch_001d0624.cpp has the whole list). */
static inline void SetState(ChallengeMenu *self, int state)
{
    self->state = state;
    switch (state) {
    case 2:
        FUN_001dff28(self->panel);
        self->chosen = 0;
        FUN_001dfd08(self);
        break;
    case 3:
        FUN_001bfc3c(DAT_003eaad8, 3);
        FUN_001dfcd0();
        FUN_002b3c08(self->letter);
        break;
    case 5:
        FUN_001dfcd0();
        FUN_002b3c70(self->letter);
        break;
    case 4:
        FUN_001bfc3c(DAT_003eaad8, 3);
    case 6:
        self->chosen = 1;
        self->frame = 0;
        FUN_001e7d1c(DAT_003f3458);
        if (FUN_001dfcc8(self->letter) != 1)
            FUN_002b0e70(self->letter, 24);
        if (self->state == 6) {
            FUN_001df9f4(self->panel);
            FUN_001dfc70(self, 0);
        }
        break;
    case 7:
        FUN_001dfcd0();
        self->chosen = 1;
        FUN_00242fc4(DAT_003f3994);
        if (!FUN_0023bc90())
            FUN_002b3d2c(self->letter);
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
extern "C" void FUN_001e6e2c(ChallengeMenu *self)
{
    if (!self->active)
        return;
    if ((self->state == 7 && FUN_002b16e4(self->letter)) || self->state == 8)
        return;
    if (self->state == 7) {
        FUN_00243618(DAT_003f3994);
        if (!FUN_002b16e4(self->letter) && self->state != 8)
            FUN_002b1710(self->letter);
        int lobby = DAT_003f3994->state;
        if (lobby == 9) {
            SetState(self, 2);
            FUN_002b1740(self->letter);
        } else if (IsOver(lobby)) {
            int who = FUN_0023bc78();
            if (!(who >= 0 && who < 10)) {
                FUN_001df9b4(DAT_002d73b4, DAT_002d7394, DAT_002d7384, 418);
                for (;;) {}
            }
            if (FUN_0023bc90()) {
                SetState(self, 6);
            } else if (DAT_003ea8e8->seen[who] == 0) {
                DAT_003ea8e8->seen[who] = 1;
                SetState(self, 5);
            } else {
                SetState(self, 6);
            }
            FUN_002b1740(self->letter);
        }
        return;
    }
    FUN_00108a2c(self);
    int choice = self->panel->choice;
    switch (self->state) {
    case 0: {
        float x = FUN_001dfd84(self, 0)->x;
        x += 0.5f * -x;
        FUN_001dfd84(self, 0)->x = x;
        FUN_00108dac(self);
        if (fabsf(x) < 16.0f)
            FUN_001e77e4(self, 1);
        break;
    }
    case 1: {
        short at = FUN_001e4030(self->item[1]);
        short step = (short)(int)(0.5f * (float)(self->x[1] - at));
        int next;
        if (step <= 0)
            next = (short)(at + 1);
        else
            next = (short)(at + step);
        FUN_001dfd98(self->item[1], next);
        float x = FUN_001dfd84(self, 0)->x;
        x += 0.5f * -x;
        if (fabsf(x) < 1.0f)
            x = 0.0f;
        FUN_001dfd84(self, 0)->x = x;
        FUN_00108dac(self);
        if (self->x[1] - (short)next <= 0)
            FUN_001e77e4(self, 2);
        break;
    }
    case 2:
        if (!self->panel->refused && self->panel->decided) {
            if (choice == 0)
                SetState(self, 3);
            else if (choice == 1)
                SetState(self, 4);
            self->panel->decided = 0;
        } else if (!self->panel->refused && Released(DAT_003751d4)) {
            self->active = 0;
        } else if (self->panel->refused) {
            FUN_001bfc3c(DAT_003eaad8, 1);
        }
        break;
    case 3:
        self->panel->SetVisible(1);
        if (!FUN_002b0bec(self->letter) && !FUN_002b16e4(self->letter))
            SetState(self, 7);
        break;
    case 4:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_00105470(self->item[i], i != 1);
        if (self->frame >= 40)
            FUN_00244258(DAT_003f39a8, 43);
        break;
    case 5:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_00105470(self->item[i], i != 0);
        if (!FUN_002b0bec(self->letter))
            SetState(self, 6);
        break;
    case 6:
        self->panel->SetVisible(1);
        for (int i = 0; i < 2u; i++)
            FUN_00105470(self->item[i], i != 0);
        if (self->frame == 39) {
            if (DAT_003f3b50 != 0)
                FUN_002a48c4(DAT_003f3b50, 1, 65535.0f);
        }
        if (self->frame >= 40)
            FUN_00244258(DAT_003f39a8, 76);
        break;
    case 7:
        break;
    }
    if (self->state != 0 && self->state != 1) {
        for (int i = 0; i < 2u; i++) {
            FUN_001055d8(self->item[i]);
            Approach(self->scale[i], i == choice ? 1.0f : 0.85f, 0.7f);
            Scale(self->item[i], self->scale[i]);
            CenterAt(self->item[i], self->x[i], self->y[i]);
        }
    }
    const char *text = TextGet(FUN_001991d4(18), 1, choice);
    FUN_0011988c(FUN_0008f170(DAT_003e1a08), text, 0);
    FUN_0008f170(DAT_003e1a08)->Update();
    self->frame++;
}
