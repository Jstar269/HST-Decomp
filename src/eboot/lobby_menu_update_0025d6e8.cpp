/* HSTMATCH module=EBOOT.BIN start=0x0025d6e8 end=0x0025dd90 symbol=FUN_0025d6e8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (layout and helpers after titleinfo_menu_update_0028e750.cpp and center_two_widgets_x_0025d5c4.cpp); exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

enum { TEXT_BANK_TITLES = 18, MESSAGE_DELAY = 60, SE_PLAYER_JOINED = 22 };

struct Rect {
    char pad00[4];
    short x0;                           /* 0x04 */
    short y0;
    short x1;                           /* 0x08 */
    short y1;
    short pad0c;
    unsigned short flags;               /* 0x0e */
};
struct List {
    char pad00[0xe8];
    unsigned char decided;              /* 0xe8 */
};
struct Group {
    virtual void m0();
    virtual void m1();
    virtual void Hide(int);
};
struct Game {
    char pad000[0x18];
    char name[0x58 - 0x18];             /* 0x18 */
    int kind;                           /* 0x58 */
    char pad05c[0x2c08 - 0x5c];
    int selected;                       /* 0x2c08 */
    int count;                          /* 0x2c0c */
};
struct Adhoc { char pad00[0x28]; int state; };
struct Cam {
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5(int);
    virtual void c6(float);
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
};
struct Header {
    virtual void m0();
    virtual void m1();
    virtual void Update();
};
struct DialogList { char pad00[0x10]; Rect **items; };
struct Dialog {
    char pad00[0x54];
    DialogList *list;                   /* 0x54 */
    char pad58[0x68 - 0x58];
    int mode;                           /* 0x68 */
};
enum Page { PAGE_A, PAGE_B };
struct Menu {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual int IsActive();
    char pad004[0x55 - 4];
    unsigned char closing;              /* 0x55 */
    char pad056[2];
    List *list;                         /* 0x58 */
    Game *game;                         /* 0x5c */
    int mode;                           /* 0x60 */
    int timer;                          /* 0x64 */
    Group *room;                        /* 0x68 */
    char pad06c[0x84 - 0x6c];
    Page page;                           /* 0x84 */
    char pad088[0x32c - 0x88];
    char message[0x38c - 0x32c];        /* 0x32c */
    Rect *tens;                         /* 0x38c */
    Rect *ones;                         /* 0x390 */
    Rect *totalTens;                    /* 0x394 */
    Rect *totalOnes;                    /* 0x398 */
    short pad39c;
    short onesX;                        /* 0x39e */
    short pad3a0;
    short totalOnesX;                   /* 0x3a2 */
    char pad3a4[0x3c4 - 0x3a4];
    Rect *titleBg;                      /* 0x3c4 */
    int players;                        /* 0x3c8 */
};

extern "C" {
extern unsigned char DAT_003417be;
extern PadState *DAT_002cfc8c;
extern Cam *DAT_003386c0;
extern void *DAT_003386c8;
extern Adhoc *DAT_00338ac4;
extern Dialog *DAT_003415ac;
extern char DAT_0034179c[];
extern char DAT_002fd90c[];             /* "" */
Header *FUN_0008d994(void *);
void FUN_000143b0(char *, const char *, ...);
void FUN_000ffb3c(Rect *, bool);
void FUN_00103128(Menu *);
void FUN_00103628(void *, int);
void FUN_001036f8(Menu *, bool);
int FUN_0010ba20(List *, int *, int, int);
void FUN_00110a78(Header *, const char *, int);
void FUN_00114168(Dialog *, int, const char *, int, int);
int FUN_0011564c(Dialog *);
int FUN_001155c0(Dialog *);
TextBank *FUN_0018c9f4(int);
void FUN_001b1c44(void *, int);
void FUN_0025ccfc(Menu *, int mode);
void FUN_0025cf20(Menu *);
void FUN_0025d580(Menu *);
void FUN_00283c14(Game *);
int FUN_00285e84(Game *);
}

static inline short Width(const Rect *r) { return r->x1 - r->x0; }
static inline void SetX(Rect *r, short x)
{
    short d = x - r->x0;
    r->x0 = x;
    r->x1 += d;
}
static inline void MoveX(Rect *r, short d)
{
    r->x0 += d;
    r->x1 += d;
}
static inline void CenterDigits(Menu *self)
{
    FUN_000ffb3c(self->titleBg, false);
    if (self->tens->flags & 3) {
        SetX(self->ones, self->onesX);
        MoveX(self->ones, -Width(self->ones) / 2);
    }
    if (self->totalTens->flags & 3) {
        SetX(self->totalOnes, self->totalOnesX);
        MoveX(self->totalOnes, -Width(self->totalOnes) / 2);
    }
}

/* Per-frame update of the lobby menu: follows the network state, moves the cursor and runs the menu's state. */
extern "C" void FUN_0025d6e8(Menu *self)
{
    if (self->IsActive() == 0)
        return;
    DAT_003417be = 0;
    DAT_003386c0->c6(99980.0f);
    DAT_003386c0->c5(-256);
    DAT_003386c0->c11();
    FUN_00283c14(self->game);
    FUN_00103128(self);
    int state = 12;
    if (DAT_00338ac4 != 0)
        state = DAT_00338ac4->state;
    if (self->game->count == 0 && self->mode == 1) {
        FUN_0025ccfc(self, 0);
        return;
    }
    if (state == 8 && FUN_00285e84(self->game)) {
        self->closing = 1;
        FUN_0025d580(self);
        if (self->game->kind == 2)
            DAT_003417be = 1;
        return;
    }
    if (state == 6) {
        FUN_0025d580(self);
        return;
    }
    if (state == 7) {
        FUN_0025ccfc(self, 3);
        return;
    }
    bool shown = (DAT_003415ac->list->items[0]->flags & 3) != 0;
    FUN_001036f8(self, !shown);
    self->room->Hide(0);
    if (self->list->decided != 0 && self->game->count > 0) {
        if (state == 5)
            FUN_0025ccfc(self, 2);
        self->list->decided = 0;
    } else if (DAT_002cfc8c->byte8b.st0 == 0 && self->game->count > 0) {
        FUN_001b1c44(DAT_0034179c, 6);
        self->page = self->page == PAGE_A ? PAGE_B : PAGE_A;
    } else {
        int selected = self->game->selected;
        if (FUN_0010ba20(self->list, &selected, self->game->count, 0))
            FUN_001b1c44(DAT_0034179c, 1);
        self->game->selected = selected;
    }
    FUN_0025cf20(self);
    switch (self->mode) {
    case 0:
        FUN_00110a78(FUN_0008d994(DAT_003386c8), DAT_002fd90c, 0);
        if (self->game->count > 0)
            FUN_0025ccfc(self, 1);
        else
            FUN_0025d580(self);
        FUN_00103628(FUN_0008d994(DAT_003386c8), 1);
        break;
    case 1: {
        TextBank *bank = FUN_0018c9f4(TEXT_BANK_TITLES);
        const char *name = self->game->name;
        FUN_000143b0(self->message, TextGet(bank, 11, 0), name);
        FUN_00110a78(FUN_0008d994(DAT_003386c8), self->message, 0);
        FUN_00103628(FUN_0008d994(DAT_003386c8), 0);
        if (self->players < self->game->count)
            FUN_001b1c44(DAT_0034179c, SE_PLAYER_JOINED);
        self->players = self->game->count;
        break;
    }
    case 2:
        if (self->timer >= MESSAGE_DELAY && DAT_003415ac->mode == 0)
            FUN_00114168(DAT_003415ac, 3, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), 16, 1), 0, 0);
        if (FUN_0011564c(DAT_003415ac))
            FUN_0025ccfc(self, 0);
        else
            FUN_0025d580(self);
        FUN_00103628(FUN_0008d994(DAT_003386c8), 1);
        break;
    case 3:
        if (FUN_001155c0(DAT_003415ac))
            FUN_0025ccfc(self, 0);
        else
            FUN_0025d580(self);
        FUN_00103628(FUN_0008d994(DAT_003386c8), 1);
        break;
    }
    CenterDigits(self);
    FUN_0008d994(DAT_003386c8)->Update();
    self->timer++;
}
