/* HSTMATCH module=hstp_trans_main.prx start=0x002753cc end=0x00275a88 symbol=FUN_002753cc lang=c++ */
/* Reconstruction by an AI agent: port of char_menu_update_00264550.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

enum { LEVELS = 3, EXIT_DELAY = 60 };
enum { SEQ_LEAVE = 30, SEQ_PAIRS = 63, SEQ_SINGLES = 64, SEQ_TEAM = 65, SEQ_TEAM_DOUBLES = 66 };

struct Item {
    char pad00[0xe];
    unsigned short flags;               /* 0x0e */
};
struct List {
    virtual void m0();
    virtual void Show(int off);
    char pad04[0xdc - 4];
    int cursor;                         /* 0xdc */
    char pade0[0xe8 - 0xe0];
    unsigned char decided;              /* 0xe8 */
    unsigned char blocked;              /* 0xe9 */
    unsigned char moved;                /* 0xea */
};
struct Game {
    char pad000[0x58];
    int kind;                           /* 0x58 */
    char pad05c[0x74 - 0x5c];
    int level[2];                       /* 0x74 */
    char pad07c[4];
    int rule;                           /* 0x80 */
    char pad084[0x4fc - 0x84];
    unsigned char started;              /* 0x4fc */
    char pad4fd[0x61c - 0x4fd];
    int seat;                           /* 0x61c */
};
struct Digit { char pad00[0x24]; int frame; int first; void Set(int n) { frame = n; first = n; } };
struct Widget;
struct Screen {
    char pad000[0x58];
    List *list;                         /* 0x58 */
    char pad05c[0x51c - 0x5c];
    unsigned char hidden;               /* 0x51c */
    char pad51d[0x640 - 0x51d];
    Game *game;                         /* 0x640 */
    char pad644[0x6c0 - 0x644];
    Widget *marks[2][LEVELS];           /* 0x6c0 */
    Digit *digit[2];                    /* 0x6d8 */
    char pad6e0[4];
    int digitBase;                      /* 0x6e4 */
    char pad6e8[0x1850 - 0x6e8];
    int state;                          /* 0x1850 */
    int prev;                           /* 0x1854 */
    int timer;                          /* 0x1858 */
};
struct SubMenu {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual bool Closed();
};
struct Adhoc { char pad000[0x190]; int peers; };
struct Dialog;

extern "C" {
extern PadState *DAT_003751d4;
extern Adhoc *DAT_003e1e04;
extern Dialog *DAT_003ea8ec;
extern SubMenu *DAT_003f3af4;
extern char DAT_003eaad8[];
extern char DAT_003f39a8[];
void FUN_0001de88(PadState *, int bits, int on);
void FUN_00048e38(int);
void FUN_00105470(Widget *, bool);
void FUN_00108f54(Dialog *, int);
Item *FUN_001112e4(List *);
void FUN_00111aa4(List *, int, int);
int FUN_001204dc(Dialog *);
int FUN_001205f0(Dialog *);
void FUN_001bfc3c(void *, int);
void FUN_00244258(void *, int);
void FUN_00274e08(Screen *, int state);
void FUN_00292408(Game *);
void FUN_002b40c8(void);
}

static inline bool Pressed(int state) { return !state; }

/* Per-frame step of the character screen: moves through its states and tells whether the screen is finished. */
extern "C" int FUN_002753cc(Screen *self)
{
    if (self->state == 2 && self->game->kind == 1 && self->list->cursor == 1) {
        if (DAT_003751d4->byte89.st0 >= 0) {
            FUN_00111aa4(self->list, 0, 0);
            FUN_0001de88(DAT_003751d4, 16, 1);
        } else if (DAT_003751d4->byte89.st2 >= 0) {
            FUN_00111aa4(self->list, 2, 0);
        }
    }
    if (self->list->moved != 0) {
        if ((FUN_001112e4(self->list)->flags & 3) == 0)
            FUN_001bfc3c(DAT_003eaad8, 1);
    }
    if (self->state == 6) {
        if (self->timer >= EXIT_DELAY) {
            FUN_00048e38(1);
            FUN_002b40c8();
            FUN_00292408(self->game);
            FUN_00244258(DAT_003f39a8, SEQ_LEAVE);
            return 1;
        }
    } else if (self->state == 5) {
        if (FUN_001204dc(DAT_003ea8ec)) {
            FUN_00108f54(DAT_003ea8ec, 1);
            if (FUN_001205f0(DAT_003ea8ec) == 0)
                FUN_00274e08(self, 6);
            else
                FUN_00274e08(self, self->prev == 2 ? 2 : 1);
        }
    } else if (self->state == 0) {
        if (DAT_003e1e04 != 0 && DAT_003e1e04->peers > 0)
            FUN_00274e08(self, 1);
    } else if (self->state == 2) {
        if (Pressed(DAT_003751d4->byte8b.st2)) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            FUN_00274e08(self, 1);
        } else if (self->list->blocked != 0) {
            FUN_001bfc3c(DAT_003eaad8, 5);
        } else if (self->list->decided != 0) {
            switch (self->list->cursor) {
            case 0:
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00274e08(self, 3);
                break;
            case 1:
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00274e08(self, 4);
                break;
            case 2:
                FUN_001bfc3c(DAT_003eaad8, 3);
                if ((self->game->rule == 1 && self->game->seat == 2) || self->game->rule == 2)
                    FUN_00244258(DAT_003f39a8, SEQ_TEAM_DOUBLES);
                else
                    FUN_00244258(DAT_003f39a8, SEQ_TEAM);
                return 1;
            case 3:
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00274e08(self, 5);
                break;
            }
            self->list->decided = 0;
        }
    } else if (self->state == 3) {
        if (DAT_003f3af4->Closed())
            FUN_00274e08(self, 2);
    } else if (self->state == 4) {
        if (self->list->decided != 0) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            self->game->level[self->list->cursor / LEVELS] = self->list->cursor % LEVELS;
            self->list->decided = 0;
        }
        FUN_00105470(self->marks[0][0], self->game->level[0] != 0);
        FUN_00105470(self->marks[0][1], self->game->level[0] != 1);
        FUN_00105470(self->marks[0][2], self->game->level[0] != 2);
        FUN_00105470(self->marks[1][0], self->game->level[1] != 0);
        FUN_00105470(self->marks[1][1], self->game->level[1] != 1);
        FUN_00105470(self->marks[1][2], self->game->level[1] != 2);
        self->digit[0]->Set(self->digitBase + self->game->level[0]);
        self->digit[1]->Set(self->digitBase + self->game->level[1]);
        if (Pressed(DAT_003751d4->byte8b.st2)) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            FUN_00274e08(self, 2);
        }
    } else if (self->state != 7 && self->state != 8 && self->state != 9) {
        if (DAT_003751d4->byte88.st0 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            FUN_00274e08(self, 5);
        } else if (DAT_003751d4->byte8b.st0 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 6);
            self->hidden = !self->hidden;
        } else if (self->list->decided != 0) {
            if (self->list->cursor == 0) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00274e08(self, 2);
            } else if (self->list->cursor == 1) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                self->game->started = 1;
                self->list->Show(1);
            }
        } else if (Pressed(DAT_003751d4->byte8b.st2)) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            switch (self->game->rule) {
            case 1:
                if (self->game->seat == 2)
                    FUN_00244258(DAT_003f39a8, SEQ_SINGLES);
                else
                    FUN_00244258(DAT_003f39a8, SEQ_PAIRS);
                break;
            case 2:
                FUN_00244258(DAT_003f39a8, SEQ_SINGLES);
                break;
            case 0:
            case 3:
                FUN_00244258(DAT_003f39a8, SEQ_PAIRS);
                break;
            }
            return 1;
        }
    }
    return 0;
}
