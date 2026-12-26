/* HSTMATCH module=EBOOT.BIN start=0x00264550 end=0x00264c0c symbol=FUN_00264550 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (screen layout of state_enter_00263f8c.cpp); exact match verified; names and types await human review. */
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
extern PadState *DAT_002cfc8c;
extern Adhoc *DAT_00338ac4;
extern Dialog *DAT_003415ac;
extern SubMenu *DAT_0034a7c4;
extern char DAT_0034179c[];
extern char DAT_0034a678[];
void FUN_0001e23c(PadState *, int bits, int on);
void FUN_00049094(int);
void FUN_000ffb3c(Widget *, bool);
void FUN_00103628(Dialog *, int);
Item *FUN_0010b29c(List *);
void FUN_0010b8cc(List *, int, int);
int FUN_001155c0(Dialog *);
int FUN_001156d4(Dialog *);
void FUN_001b1c44(void *, int);
void FUN_00234158(void *, int);
void FUN_00263f8c(Screen *, int state);
void FUN_00281090(Game *);
void FUN_002a4938(void);
}

static inline bool Pressed(int state) { return !state; }

/* Per-frame step of the character screen: moves through its states and tells whether the screen is finished. */
extern "C" int FUN_00264550(Screen *self)
{
    if (self->state == 2 && self->game->kind == 1 && self->list->cursor == 1) {
        if (DAT_002cfc8c->byte89.st0 >= 0) {
            FUN_0010b8cc(self->list, 0, 0);
            FUN_0001e23c(DAT_002cfc8c, 16, 1);
        } else if (DAT_002cfc8c->byte89.st2 >= 0) {
            FUN_0010b8cc(self->list, 2, 0);
        }
    }
    if (self->list->moved != 0) {
        if ((FUN_0010b29c(self->list)->flags & 3) == 0)
            FUN_001b1c44(DAT_0034179c, 1);
    }
    if (self->state == 6) {
        if (self->timer >= EXIT_DELAY) {
            FUN_00049094(1);
            FUN_002a4938();
            FUN_00281090(self->game);
            FUN_00234158(DAT_0034a678, SEQ_LEAVE);
            return 1;
        }
    } else if (self->state == 5) {
        if (FUN_001155c0(DAT_003415ac)) {
            FUN_00103628(DAT_003415ac, 1);
            if (FUN_001156d4(DAT_003415ac) == 0)
                FUN_00263f8c(self, 6);
            else
                FUN_00263f8c(self, self->prev == 2 ? 2 : 1);
        }
    } else if (self->state == 0) {
        if (DAT_00338ac4 != 0 && DAT_00338ac4->peers > 0)
            FUN_00263f8c(self, 1);
    } else if (self->state == 2) {
        if (Pressed(DAT_002cfc8c->byte8b.st2)) {
            FUN_001b1c44(DAT_0034179c, 4);
            FUN_00263f8c(self, 1);
        } else if (self->list->blocked != 0) {
            FUN_001b1c44(DAT_0034179c, 5);
        } else if (self->list->decided != 0) {
            switch (self->list->cursor) {
            case 0:
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_00263f8c(self, 3);
                break;
            case 1:
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_00263f8c(self, 4);
                break;
            case 2:
                FUN_001b1c44(DAT_0034179c, 3);
                if ((self->game->rule == 1 && self->game->seat == 2) || self->game->rule == 2)
                    FUN_00234158(DAT_0034a678, SEQ_TEAM_DOUBLES);
                else
                    FUN_00234158(DAT_0034a678, SEQ_TEAM);
                return 1;
            case 3:
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_00263f8c(self, 5);
                break;
            }
            self->list->decided = 0;
        }
    } else if (self->state == 3) {
        if (DAT_0034a7c4->Closed())
            FUN_00263f8c(self, 2);
    } else if (self->state == 4) {
        if (self->list->decided != 0) {
            FUN_001b1c44(DAT_0034179c, 3);
            self->game->level[self->list->cursor / LEVELS] = self->list->cursor % LEVELS;
            self->list->decided = 0;
        }
        FUN_000ffb3c(self->marks[0][0], self->game->level[0] != 0);
        FUN_000ffb3c(self->marks[0][1], self->game->level[0] != 1);
        FUN_000ffb3c(self->marks[0][2], self->game->level[0] != 2);
        FUN_000ffb3c(self->marks[1][0], self->game->level[1] != 0);
        FUN_000ffb3c(self->marks[1][1], self->game->level[1] != 1);
        FUN_000ffb3c(self->marks[1][2], self->game->level[1] != 2);
        self->digit[0]->Set(self->digitBase + self->game->level[0]);
        self->digit[1]->Set(self->digitBase + self->game->level[1]);
        if (Pressed(DAT_002cfc8c->byte8b.st2)) {
            FUN_001b1c44(DAT_0034179c, 4);
            FUN_00263f8c(self, 2);
        }
    } else if (self->state != 7 && self->state != 8 && self->state != 9) {
        if (DAT_002cfc8c->byte88.st0 == 0) {
            FUN_001b1c44(DAT_0034179c, 3);
            FUN_00263f8c(self, 5);
        } else if (DAT_002cfc8c->byte8b.st0 == 0) {
            FUN_001b1c44(DAT_0034179c, 6);
            self->hidden = !self->hidden;
        } else if (self->list->decided != 0) {
            if (self->list->cursor == 0) {
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_00263f8c(self, 2);
            } else if (self->list->cursor == 1) {
                FUN_001b1c44(DAT_0034179c, 3);
                self->game->started = 1;
                self->list->Show(1);
            }
        } else if (Pressed(DAT_002cfc8c->byte8b.st2)) {
            FUN_001b1c44(DAT_0034179c, 4);
            switch (self->game->rule) {
            case 1:
                if (self->game->seat == 2)
                    FUN_00234158(DAT_0034a678, SEQ_SINGLES);
                else
                    FUN_00234158(DAT_0034a678, SEQ_PAIRS);
                break;
            case 2:
                FUN_00234158(DAT_0034a678, SEQ_SINGLES);
                break;
            case 0:
            case 3:
                FUN_00234158(DAT_0034a678, SEQ_PAIRS);
                break;
            }
            return 1;
        }
    }
    return 0;
}
