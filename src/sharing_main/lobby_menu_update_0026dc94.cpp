/* HSTMATCH module=hstp_trans_main.prx start=0x0026dc94 end=0x0026e410 symbol=FUN_0026dc94 lang=c++ */
/* Reconstruction by an AI agent: port of lobby_menu_update_0025d6e8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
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
struct DialogList { char pad00[0x10]; Rect **items; int count; };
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
extern char DAT_002d0050[]; /* "sprite.h" */
extern char DAT_002d005c[]; /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern char DAT_002d0090[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern char DAT_003f39a8[];
void FUN_00244258(void *, int);
void FUN_0026e410(const char *, const char *, const char *, int);
extern unsigned char DAT_003eaaf6;
extern PadState *DAT_003751d4;
extern Cam *DAT_003e1a00;
extern void *DAT_003e1a08;
extern Adhoc *DAT_003e1e04;
extern Dialog *DAT_003ea8ec;
extern char DAT_003eaad8[];
extern char DAT_003a64b4[];             /* "" */
Header *FUN_0008f170(void *);
void FUN_000143b0(char *, const char *, ...);
void FUN_00105470(Rect *, bool);
void FUN_00108a2c(Menu *);
void FUN_00108f54(void *, int);
void FUN_00109024(Menu *, bool);
int FUN_00111bf8(List *, int *, int, int);
void FUN_0011988c(Header *, const char *, int);
void FUN_0011e940(Dialog *, int, const char *, int, int);
bool FUN_00120568(Dialog *);
int FUN_001204dc(Dialog *);
TextBank *FUN_001991d4(int);
void FUN_001bfc3c(void *, int);
void FUN_0026d1ac(Menu *, int mode);
void FUN_0026d4cc(Menu *);
void FUN_0026db2c(Menu *);
void FUN_0029513c(Game *);
int FUN_00297494(Game *);
}

static inline bool Pressed(int state) { return !state; }
static inline Rect *FirstItem(Dialog *self)
{
    DialogList *list = self->list;
    if (!(list->count > 0)) { /* sprite_index 0 */
        FUN_0026e410(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return list->items[0];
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
    FUN_00105470(self->titleBg, false);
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
extern "C" void FUN_0026dc94(Menu *self)
{
    if (self->IsActive() == 0)
        return;
    DAT_003eaaf6 = 0;
    DAT_003e1a00->c6(99980.0f);
    DAT_003e1a00->c5(-256);
    DAT_003e1a00->c11();
    FUN_0029513c(self->game);
    FUN_00108a2c(self);
    int state = 12;
    if (DAT_003e1e04 != 0)
        state = DAT_003e1e04->state;
    if (self->game->count == 0 && self->mode == 1) {
        FUN_0026d1ac(self, 0);
        return;
    }
    if (state == 8 && FUN_00297494(self->game)) {
        self->closing = 1;
        FUN_0026db2c(self);
        if (self->game->kind == 2)
            DAT_003eaaf6 = 1;
        return;
    }
    if (state == 6) {
        FUN_0026db2c(self);
        return;
    }
    if (state == 7) {
        FUN_0026d1ac(self, 3);
        return;
    }
    bool shown = (FirstItem(DAT_003ea8ec)->flags & 3) != 0;
    FUN_00109024(self, !shown);
    self->room->Hide(0);
    if (self->list->decided != 0 && self->game->count > 0) {
        if (state == 5)
            FUN_0026d1ac(self, 2);
        self->list->decided = 0;
    } else if (DAT_003751d4->byte8b.st0 == 0 && self->game->count > 0) {
        FUN_001bfc3c(DAT_003eaad8, 6);
        self->page = self->page == PAGE_A ? PAGE_B : PAGE_A;
    } else {
        int selected = self->game->selected;
        if (FUN_00111bf8(self->list, &selected, self->game->count, 0))
            FUN_001bfc3c(DAT_003eaad8, 1);
        self->game->selected = selected;
    }
    FUN_0026d4cc(self);
    switch (self->mode) {
    case 0:
        FUN_0011988c(FUN_0008f170(DAT_003e1a08), DAT_003a64b4, 0);
        if (self->game->count > 0)
            FUN_0026d1ac(self, 1);
        else
            FUN_0026db2c(self);
        FUN_00108f54(FUN_0008f170(DAT_003e1a08), 1);
        break;
    case 1: {
        TextBank *bank = FUN_001991d4(TEXT_BANK_TITLES);
        const char *name = self->game->name;
        FUN_000143b0(self->message, TextGet(bank, 11, 0), name);
        FUN_0011988c(FUN_0008f170(DAT_003e1a08), self->message, 0);
        FUN_00108f54(FUN_0008f170(DAT_003e1a08), 0);
        if (self->players < self->game->count)
            FUN_001bfc3c(DAT_003eaad8, SE_PLAYER_JOINED);
        self->players = self->game->count;
        break;
    }
    case 2:
        if (self->timer >= MESSAGE_DELAY && DAT_003ea8ec->mode == 0)
            FUN_0011e940(DAT_003ea8ec, 3, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), 16, 1), 0, 0);
        if (FUN_00120568(DAT_003ea8ec))
            FUN_0026d1ac(self, 0);
        else
            FUN_0026db2c(self);
        FUN_00108f54(FUN_0008f170(DAT_003e1a08), 1);
        break;
    case 3:
        if (FUN_001204dc(DAT_003ea8ec))
            FUN_0026d1ac(self, 0);
        else
            FUN_0026db2c(self);
        FUN_00108f54(FUN_0008f170(DAT_003e1a08), 1);
        break;
    }
    CenterDigits(self);
    FUN_0008f170(DAT_003e1a08)->Update();
    self->timer++;
    bool leave;
    switch (self->mode) {
    case 0:
        leave = FUN_00120568(DAT_003ea8ec);
        break;
    case 1:
        leave = Pressed(DAT_003751d4->byte8b.st2);
        if (leave)
            FUN_001bfc3c(DAT_003eaad8, 4);
        break;
    default:
        leave = false;
        break;
    }
    if (leave) {
        FUN_00108f54(DAT_003ea8ec, 1);
        FUN_00244258(DAT_003f39a8, 29);
    }
}
