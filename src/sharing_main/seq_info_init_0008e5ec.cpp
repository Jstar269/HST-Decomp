/* HSTMATCH module=hstp_trans_main.prx start=0x0008e5ec end=0x0008e7c8 symbol=FUN_0008e5ec lang=c++ */
/* Reconstruction by an AI agent: port of FUN_0008cea4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/seq_info.h"

extern "C" {
extern SeqSource *DAT_003ea8e8;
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
    FUN_0008e830(info->chunk[0].unk108, DAT_003ea8e8->unk04);
    FUN_0008e818(info->chunk[0].unk118, DAT_003ea8e8->unk18);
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
