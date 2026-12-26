/* HSTMATCH module=EBOOT.BIN start=0x00262c14 end=0x0026330c symbol=FUN_00262c14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (screen layout of room_menu_set_mode_002628b4.cpp); exact match verified; names and types await human review. */
#include "hst/pad_state.h"

enum { SEATS = 4, SEAT_OPEN = 3, HOLD_FRAMES = 15, FADE_LEAVE = 30, FADE_START = 60 };

struct Item {
    char pad00[0xe];
    unsigned short flags;               /* 0x0e */
};
struct Menu {
    char pad00[0xdc];
    int cursor;                         /* 0xdc */
};
struct Slot {
    int ids[SEATS];
    char pad10[0x458 - 0x10];
};
struct Room {
    char pad000[0x940];
    Slot slots[8];                      /* 0x940 */
};
struct Host {
    char pad00[0x3e];
    char name[0x178 - 0x3e];            /* 0x3e */
    unsigned char ready;                /* 0x178 */
    char pad179[0x198 - 0x179];
    int id;                             /* 0x198 */
};
struct Screen {
    char pad000[0x58];
    Menu *menu;                         /* 0x58 */
    char pad05c[0x51c - 0x5c];
    unsigned char hidden;               /* 0x51c */
    char pad51d[3];
    int kinds[SEATS];                   /* 0x520 */
    char pad530[0x640 - 0x530];
    Room *room;                         /* 0x640 */
    char pad644[0x1854 - 0x644];
    int mode;                           /* 0x1854 */
    int count;                          /* 0x1858 */
};
struct DialogList { char pad00[0x10]; Item **items; };
struct Dialog {
    char pad00[0x54];
    DialogList *list;                   /* 0x54 */
};
struct Fade { char pad00[8]; int frames; };

extern "C" {
extern PadState *DAT_002cfc8c;
extern Host *DAT_00338ac4;
extern Dialog *DAT_003415ac;
extern char DAT_0034179c[];
extern Fade DAT_0034a678;
Item *FUN_0010b29c(Menu *);
int FUN_000bbba4(Host *, const char *);
void FUN_001b1c44(void *, int);
void FUN_0010b8cc(Menu *, int, int);
int FUN_001155c0(Dialog *);
void FUN_00103628(Dialog *, int);
void FUN_00234158(Fade *, int);
void FUN_002628b4(Screen *, int mode);
void FUN_002634c4(Screen *);
}

static inline bool Pressed(int state) { return !state; }
static inline bool Other(int x, int id) { return !(x == id); }
static inline bool Solo()
{
    bool solo = true;
    if (DAT_00338ac4 != 0 && DAT_00338ac4->ready == 0)
        solo = false;
    return solo;
}
/* Whether another console has the seat. */
static inline bool Taken(Room *room, int seat)
{
    int a = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->name);
    bool taken = false;
    int b = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->name);
    if (Other(room->slots[b].ids[seat], DAT_00338ac4->id)) {
        if (room->slots[a].ids[seat] >= 0)
            taken = true;
    }
    return taken;
}
static inline bool Free(Screen *self, int seat)
{
    Room *room = self->room;
    bool hit = false;
    int a = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->name);
    bool taken = false;
    int b = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->name);
    if (Other(room->slots[b].ids[seat], DAT_00338ac4->id)) {
        if (room->slots[a].ids[seat] >= 0)
            taken = true;
    }
    bool free = !taken;
    if (free && self->kinds[seat] == SEAT_OPEN)
        hit = true;
    return hit;
}

/* Per-frame step of the team-select menu: moves the cursor to a free seat, picks it and waits for the others. */
extern "C" int FUN_00262c14(Screen *self)
{
    int seat = self->menu->cursor;
    if ((FUN_0010b29c(self->menu)->flags & 3) == 0) {
        if (DAT_002cfc8c->byte89.st3 == 0) {
            if (Solo()) {
                seat = (seat + SEATS - 1) % SEATS;
            } else {
                for (int i = 0; i < SEATS; i++) {
                    seat = (seat + SEATS - 1) % SEATS;
                    if (Free(self, seat))
                        break;
                }
            }
        } else if (DAT_002cfc8c->byte89.st1 == 0 || (!Solo() && !Free(self, seat))) {
            if (Solo()) {
                seat = (seat + SEATS + 1) % SEATS;
            } else {
                for (int i = 0; i < SEATS; i++) {
                    seat = (seat + SEATS + 1) % SEATS;
                    if (Free(self, seat))
                        break;
                }
            }
        }
    }
    if (seat != self->menu->cursor) {
        FUN_001b1c44(DAT_0034179c, 1);
        FUN_0010b8cc(self->menu, seat, 0);
    }
    if (self->mode == 0) {
        if ((DAT_003415ac->list->items[0]->flags & 3) == 0 && FUN_001155c0(DAT_003415ac)) {
            FUN_00103628(DAT_003415ac, 1);
        } else if (Pressed(DAT_002cfc8c->byte8b.st1)) {
            FUN_001b1c44(DAT_0034179c, 3);
            if (Solo()) {
                FUN_002634c4(self);
                return 1;
            } else {
                FUN_002628b4(self, 1);
            }
        } else if (DAT_002cfc8c->byte8b.st0 == 0) {
            FUN_001b1c44(DAT_0034179c, 6);
            self->hidden = !self->hidden;
        } else if (Pressed(DAT_002cfc8c->byte8b.st2)) {
            FUN_001b1c44(DAT_0034179c, 4);
            if (Solo()) {
                FUN_00234158(&DAT_0034a678, FADE_LEAVE);
            } else {
                FUN_00234158(&DAT_0034a678, FADE_START);
                DAT_0034a678.frames = FADE_START;
            }
            return 1;
        }
    } else if (self->mode == 1) {
        int own = self->menu->cursor;
        Room *room = self->room;
        int me = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->name);
        if (room->slots[me].ids[own] == DAT_00338ac4->id && self->count >= HOLD_FRAMES) {
            FUN_002634c4(self);
            return 1;
        }
        if (Taken(self->room, own))
            FUN_002628b4(self, 2);
    } else if (self->mode == 2) {
        if (FUN_001155c0(DAT_003415ac))
            FUN_002628b4(self, 0);
    }
    return 0;
}
