/* HSTMATCH module=hstp_trans_main.prx start=0x00273a5c end=0x00274188 symbol=FUN_00273a5c lang=c++ */
/* Reconstruction by an AI agent: port of room_menu_update_00262c14.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
struct DialogList { char pad00[0x10]; Item **items; int count; };
struct Dialog {
    char pad00[0x54];
    DialogList *list;                   /* 0x54 */
};
struct Fade { char pad00[8]; int frames; };

extern "C" {
extern char DAT_002d0050[]; /* "sprite.h" */
extern char DAT_002d005c[]; /* the assert's expression */
extern char DAT_002d0090[]; /* assert format */
void FUN_002736d0(const char *, const char *, const char *, int);
extern PadState *DAT_003751d4;
extern Host *DAT_003e1e04;
extern Dialog *DAT_003ea8ec;
extern char DAT_003eaad8[];
extern Fade DAT_003f39a8;
Item *FUN_001112e4(Menu *);
int FUN_000bf018(Host *, const char *);
void FUN_001bfc3c(void *, int);
void FUN_00111aa4(Menu *, int, int);
int FUN_001204dc(Dialog *);
void FUN_00108f54(Dialog *, int);
void FUN_00244258(Fade *, int);
void FUN_002736fc(Screen *, int mode);
void FUN_00274340(Screen *);
}

static inline Item *FirstItem(Dialog *self)
{
    DialogList *list = self->list;
    if (!(list->count > 0)) { /* sprite_index 0 */
        FUN_002736d0(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return list->items[0];
}
static inline bool Pressed(int state) { return !state; }
static inline bool Other(int x, int id) { return !(x == id); }
static inline bool Solo()
{
    bool solo = true;
    if (DAT_003e1e04 != 0 && DAT_003e1e04->ready == 0)
        solo = false;
    return solo;
}
/* Whether another console has the seat. */
static inline bool Taken(Room *room, int seat)
{
    int a = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->name);
    bool taken = false;
    int b = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->name);
    if (Other(room->slots[b].ids[seat], DAT_003e1e04->id)) {
        if (room->slots[a].ids[seat] >= 0)
            taken = true;
    }
    return taken;
}
static inline bool Free(Screen *self, int seat)
{
    Room *room = self->room;
    bool hit = false;
    int a = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->name);
    bool taken = false;
    int b = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->name);
    if (Other(room->slots[b].ids[seat], DAT_003e1e04->id)) {
        if (room->slots[a].ids[seat] >= 0)
            taken = true;
    }
    bool free = !taken;
    if (free && self->kinds[seat] == SEAT_OPEN)
        hit = true;
    return hit;
}

/* Per-frame step of the team-select menu: moves the cursor to a free seat, picks it and waits for the others. */
extern "C" int FUN_00273a5c(Screen *self)
{
    int seat = self->menu->cursor;
    if ((FUN_001112e4(self->menu)->flags & 3) == 0) {
        if (DAT_003751d4->byte89.st3 == 0) {
            if (Solo()) {
                seat = (seat + SEATS - 1) % SEATS;
            } else {
                for (int i = 0; i < SEATS; i++) {
                    seat = (seat + SEATS - 1) % SEATS;
                    if (Free(self, seat))
                        break;
                }
            }
        } else if (DAT_003751d4->byte89.st1 == 0 || (!Solo() && !Free(self, seat))) {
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
        FUN_001bfc3c(DAT_003eaad8, 1);
        FUN_00111aa4(self->menu, seat, 0);
    }
    if (self->mode == 0) {
        if ((FirstItem(DAT_003ea8ec)->flags & 3) == 0 && FUN_001204dc(DAT_003ea8ec)) {
            FUN_00108f54(DAT_003ea8ec, 1);
        } else if (Pressed(DAT_003751d4->byte8b.st1)) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            if (Solo()) {
                FUN_00274340(self);
                return 1;
            } else {
                FUN_002736fc(self, 1);
            }
        } else if (DAT_003751d4->byte8b.st0 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 6);
            self->hidden = !self->hidden;
        } else if (Pressed(DAT_003751d4->byte8b.st2)) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            if (Solo()) {
                FUN_00244258(&DAT_003f39a8, FADE_LEAVE);
            } else {
                FUN_00244258(&DAT_003f39a8, FADE_LEAVE);
                DAT_003f39a8.frames = FADE_START;
            }
            return 1;
        }
    } else if (self->mode == 1) {
        int own = self->menu->cursor;
        Room *room = self->room;
        int me = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->name);
        if (room->slots[me].ids[own] == DAT_003e1e04->id && self->count >= HOLD_FRAMES) {
            FUN_00274340(self);
            return 1;
        }
        if (Taken(self->room, own))
            FUN_002736fc(self, 2);
    } else if (self->mode == 2) {
        if (FUN_001204dc(DAT_003ea8ec))
            FUN_002736fc(self, 0);
    }
    return 0;
}
