/* HSTMATCH module=hstp_trans_main.prx start=0x0008e5ec end=0x0008e7c8 symbol=FUN_0008e5ec lang=c++ */
/* Hand-written reconstruction: port of FUN_0008cea4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/room_block.h"

/* One of three 0x120-byte sub-records. */
struct SeqChunk {
    char unk0[0xcc];
    unsigned char unkcc;                /* 0xcc cleared after construction */
    char padcd[0x108 - 0xcd];
    char unk108[0x10];                  /* 0x108 passed by address */
    char unk118[8];                     /* 0x118 passed by address */
};

struct SeqSrc {
    char pad0[4];
    char f04[0x14];
    char f18[8];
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
    unsigned char unk3ce;               /* 0x3ce */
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
};

extern "C" {
extern SeqSrc *DAT_003ea8e8;
extern char DAT_002ce9e0[];
extern void FUN_0008eadc(SeqChunk *p, int a, int b, int c, int d, int e, int f);
extern void FUN_0008ea40(SeqChunk *p);
extern void FUN_0008e9e8(void *p);
extern void FUN_0008e9b4(void *p);
extern void FUN_0008e97c(void *p);
extern void FUN_0008e93c(void *p);
extern void FUN_0008e894(void *p);
extern void FUN_0008e860(void *p);
extern void FUN_0008e830(void *p, void *src);
extern void FUN_0008e818(void *p, void *src);
extern void FUN_000114c0(void *p, int a, int b);
extern void FUN_0008d950(char *msg);
}

/* Initialises the sequence info record to its defaults. */
extern "C" void *FUN_0008e5ec(SeqInfo *info)
{
    unsigned int i;
    int *id;
    SeqChunk *chunk;

    chunk = &info->chunk[0];
    FUN_0008eadc(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008ea40(chunk);
    chunk = &info->chunk[1];
    FUN_0008eadc(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008ea40(chunk);
    chunk = &info->chunk[2];
    FUN_0008eadc(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008ea40(chunk);
    FUN_0008e9e8(&info->unk3c8);
    FUN_0008e9b4(&info->unk3dc);
    FUN_0008e97c(&info->unk3dd);
    FUN_0008e93c(&info->room);
    FUN_0008e894(&info->unk3a8);
    i = 0;
    id = info->ids;
    do {
        i++;
        *id++ = -1;
    } while (i < 4);
    info->ids[4] = -1;
    info->unk14 = 0;
    FUN_0008e860(info->unk18);
    FUN_0008ea40(&info->chunk[0]);
    info->chunk[0].unkcc = 0;
    FUN_0008ea40(&info->chunk[1]);
    FUN_0008ea40(&info->chunk[2]);
    info->chunk[1].unkcc = 0;
    info->chunk[2].unkcc = 0;
    FUN_0008e830(info->chunk[0].unk108, DAT_003ea8e8->f04);
    FUN_0008e818(info->chunk[0].unk118, DAT_003ea8e8->f18);
    info->unk3a8 = 0;
    info->unk3ac = 0;
    info->unk3b0 = 0;
    info->unk3b4 = 0;
    info->unk3c0 = 0;
    info->unk3c4 = 0;
    info->unk3b8 = 0;
    info->unk3bc = 0;
    info->unk3c8 = 0;
    info->unk3c9 = 1;
    info->unk3ca = 2;
    info->unk3cb = 0;
    info->unk3d1 = 0;
    info->unk3d2 = 0;
    info->unk3ce = 1;
    info->unk3d8 = 0;
    info->unk3dc = 0;
    info->unk3dd = 0;
    info->unk3de = 0;
    FUN_000114c0(&info->room, 0, sizeof(RoomBlock));
    info->room.unk68 = -1;
    info->room.unk6a = -1;
    info->room.unk24 = -1;
    info->unk44c = 0;
    info->unk450 = 0;
    FUN_0008d950(DAT_002ce9e0);
    return info;
}
