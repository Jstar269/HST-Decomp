/* HSTMATCH module=hstp_trans_main.prx start=0x00293b84 end=0x002946e0 symbol=FUN_00293b84 lang=c++ */
/* Reconstruction by an AI agent: port of room_seat_players_00282664.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/room_record.h"

typedef unsigned char u8;

enum { NET_CLOSED = 5 };

struct Peer {
    char address[6];
    u8 here;               /* 6 */
};

/* The ad-hoc network. */
struct Net {
    char pad00[0x28];
    int state;             /* 0x28 */
    char pad2c[0x3e - 0x2c];
    char address[6];       /* 0x3e of this console */
    char pad44[0x58 - 0x44];
    Peer peer[16];         /* 0x58 */
};

struct Room {
    u8 unk00;
    u8 waiting;            /* 0x0001 */
    char pad0002[0x5c - 2];
    int kind;              /* 0x005c */
    char pad0060[0x80 - 0x60];
    int pattern;           /* 0x0080 how the players sit at the consoles */
    char pad0084[0x940 - 0x84];
    Record heard[PEER_COUNT]; /* 0x0940 what every console told last */
    Record record[PEER_COUNT]; /* 0x1aa0 what the match uses */
    u8 ready;              /* 0x2c00 */
    char pad2c01[0x2c20 - 0x2c01];
    Record nobody;         /* 0x2c20 */
};

extern "C" {
extern Net *DAT_003e1e04;
int FUN_000bf018(Net *, const char *address);
void FUN_00293700(Room *, int peer);
void FUN_00293a38(Room *, int seat, int own, int ready, const Player *);
void FUN_002946e0(Player *, const Player *);
int FUN_00297288(Room *);
}

inline void Record::Take(const Record &o)
{
    ids = o.ids;
    unk10 = o.unk10;
    unk14 = o.unk14;
    unk18 = o.unk18;
    unk28 = o.unk28;
    unk38 = o.unk38;
    FUN_002946e0(&player, &o.player);
    FUN_002946e0(&rival, &o.rival);
    FUN_002946e0(&rival2, &o.rival2);
    address = o.address;
    info.words = o.info.words;
}

/* The record of the console whose player has the seat. */
static inline Record *FindSeat(Room *self, int seat)
{
    if (DAT_003e1e04 == 0)
        return &self->nobody;
    for (int i = 0; i < PEER_COUNT; i++) {
        if (!DAT_003e1e04->peer[i].here) {
            if (!self->heard[i].player.unked)
                continue;
            FUN_00293700(self, i);
        }
        if (self->heard[i].player.unkf4 == seat)
            return &self->heard[i];
    }
    return &self->nobody;
}

/* This console among the peers. */
static inline int OwnPeer()
{
    return FUN_000bf018(DAT_003e1e04, DAT_003e1e04->address);
}

/* Puts the players that the consoles told about on the seats of the match. */
extern "C" void FUN_00293b84(Room *self)
{
    if (DAT_003e1e04->state == NET_CLOSED)
        return;
    if (self->waiting) {
        for (int i = 0; i < 2; i++) {
            if (!DAT_003e1e04->peer[i].here) {
                if (!self->heard[i].player.unked)
                    continue;
                FUN_00293700(self, i);
            }
            self->record[i].Take(self->heard[i]);
        }
    } else if (self->kind == 0) {
        int own = OwnPeer();
        int ready = self->heard[OwnPeer()].unk14;
        for (int i = 0; i < PEER_COUNT; i++) {
            if (!DAT_003e1e04->peer[i].here) {
                if (!self->heard[i].player.unked)
                    continue;
                FUN_00293700(self, i);
            }
            if (i == own || !ready)
                self->record[i].Take(self->heard[i]);
        }
    } else {
        int own = FUN_00297288(self);
        int ready = self->heard[OwnPeer()].unk14;
        switch (self->pattern) {
        case 3: {               /* one console with a player, one with three */
            Record *a = FindSeat(self, 0);
            FUN_00293a38(self, 0, own, ready, &a->player);
            FUN_00293a38(self, 2, own, ready, &a->rival);
            FUN_00293a38(self, 3, own, ready, &a->rival2);
            FUN_00293a38(self, 1, own, ready, &FindSeat(self, 1)->player);
            break;
        }
        case 2: {               /* two consoles with two players each */
            Record *a = FindSeat(self, 0);
            FUN_00293a38(self, 0, own, ready, &a->player);
            FUN_00293a38(self, 1, own, ready, &a->rival);
            Record *b = FindSeat(self, 2);
            FUN_00293a38(self, 2, own, ready, &b->player);
            FUN_00293a38(self, 3, own, ready, &b->rival);
            break;
        }
        case 1: {               /* two consoles with a player, one with two */
            FUN_00293a38(self, 0, own, ready, &FindSeat(self, 0)->player);
            FUN_00293a38(self, 1, own, ready, &FindSeat(self, 1)->player);
            Record *b = FindSeat(self, 2);
            FUN_00293a38(self, 2, own, ready, &b->player);
            FUN_00293a38(self, 3, own, ready, &b->rival);
            break;
        }
        case 0:                 /* four consoles */
            FUN_00293a38(self, 0, own, ready, &FindSeat(self, 0)->player);
            FUN_00293a38(self, 1, own, ready, &FindSeat(self, 1)->player);
            FUN_00293a38(self, 2, own, ready, &FindSeat(self, 2)->player);
            FUN_00293a38(self, 3, own, ready, &FindSeat(self, 3)->player);
            break;
        }
    }
}
