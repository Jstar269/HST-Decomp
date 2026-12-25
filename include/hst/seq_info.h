/* What each console of a wireless game told the others: the sequence record (the source's debug text calls it
   tADH_SeqInfo) and its player sub-records. */
#ifndef HST_SEQ_INFO_H
#define HST_SEQ_INFO_H

#include "hst/room_block.h"

/* One of three 0x120-byte sub-records. */
struct SeqChunk {
    char unk0[0xcc];
    unsigned char unkcc;                /* 0xcc cleared after construction */
    char padcd[0x108 - 0xcd];
    char unk108[0x10];                  /* 0x108 passed by address */
    char unk118[8];                     /* 0x118 passed by address */
};

/* Sequence info record, set up by "tADH_SeqInfo::Init()". */
struct SeqInfo {
    int ids[5];                         /* 0x00 -1 when unset */
    unsigned char unk14;                /* 0x14 */
    char pad15[3];
    char unk18[0x40 - 0x18];            /* 0x18 passed by address */
    SeqChunk chunk[3];                  /* 0x40 */
    char pad3a0[0x3a8 - 0x3a0];
    unsigned char unk3a8;               /* 0x3a8 */
    char pad3a9[3];
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    unsigned char unk3c8;               /* 0x3c8 */
    unsigned char unk3c9;
    unsigned char unk3ca;
    unsigned char unk3cb;
    char pad3cc[2];
    unsigned char unk3ce;               /* 0x3ce checked by an assert of the Sharing build */
    char pad3cf[2];
    unsigned char unk3d1;               /* 0x3d1 */
    unsigned char unk3d2;
    char pad3d3[0x3d8 - 0x3d3];
    unsigned char unk3d8;               /* 0x3d8 */
    char pad3d9[0x3dc - 0x3d9];
    unsigned char unk3dc;               /* 0x3dc */
    unsigned char unk3dd;
    unsigned char unk3de;
    char pad3df;
    RoomBlock room;                     /* 0x3e0 */
    int unk44c;                         /* 0x44c */
    int unk450;                         /* 0x450 */
    char pad454[4];
};                                      /* size 0x458 */

/* Global system block; its two records are copied into every sequence record. */
struct SeqSource {
    char pad00[4];
    char unk04[0x14];                   /* 0x04 */
    char unk18[8];                      /* 0x18 */
};

#endif
