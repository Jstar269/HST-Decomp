/* Matching room of a wireless game ("Matching" in the source's debug text): the players, the match profile, the slots of
   the rivals and the sequence records of the four consoles. Field names are a guess from the sources that use them. */
#ifndef HST_MATCH_ROOM_H
#define HST_MATCH_ROOM_H

#include "hst/entry_records.h"
#include "hst/match_profile.h"
#include "hst/seq_info.h"

enum { ROOM_PEERS = 4, ROOM_SEATS = 4 };

/* Hardware address of the console. */
struct RoomAddr { char b[6]; };

/* Seat of a player or a computer rival (0x120 bytes). */
struct RoomSeat {
    char pad00[0x18];
    Rec200 chara;                       /* 0x18 */
    unsigned char unke0;                /* 0xe0 */
    char pade1[3];
    char name[0x114 - 0xe4];            /* 0xe4 */
    float unk114;                       /* 0x114 */
    unsigned char unk118;               /* 0x118 */
    unsigned char unk119;
    char pad11a[6];
};

struct MatchRoom {
    unsigned char unk00;
    unsigned char unk01;
    char pad02[0x16];
    char title[0x5c - 0x18];            /* 0x18 */
    int unk5c;                          /* 0x5c */
    char pad60[0x80 - 0x60];
    int teamPattern;                    /* 0x80 */
    char pad84[4];
    int players;                        /* 0x88 */
    char pad8c[8];
    Entry entries[ENTRY_TABLE_COUNT];   /* 0x94 */
    Profile profile;                    /* 0x464 */
    char pad4d0[0xc];
    unsigned char allowed;              /* 0x4dc */
    char pad4dd[0x510 - 0x4dd];
    RoomSeat seats[3];                  /* 0x510 */
    char pad870[0x888 - 0x870];
    RoomAddr address;                   /* 0x888 */
    char pad88e[0x940 - 0x88e];
    SeqInfo sent[ROOM_PEERS];           /* 0x940 */
    SeqInfo received[ROOM_PEERS];       /* 0x1aa0 */
    unsigned char ready;                /* 0x2c00 */
    unsigned char unk2c01;
    unsigned char unk2c02;
    unsigned char unk2c03;
    int unk2c04;
    int unk2c08;
    int unk2c0c;
    int netState;                       /* 0x2c10 */
    int unk2c14;
    int unk2c18;
    char pad2c1c[4];
    SeqInfo own;                        /* 0x2c20 */
    SeqInfo next;                       /* 0x3078 */
    int unk34d0;                        /* 0x34d0 */
    char pad34d4[0x38d4 - 0x34d4];
    unsigned char unk38d4;              /* 0x38d4 */
    char pad38d5[3];
    int unk38d8;                        /* 0x38d8 */
};

#endif
