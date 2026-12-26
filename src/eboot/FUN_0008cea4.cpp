/* HSTMATCH module=EBOOT.BIN start=0x0008cea4 end=0x0008d07c symbol=FUN_0008cea4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/seq_info.h"

extern "C" {
extern int *DAT_003415a8;
extern char s_tADH_SeqInfo__Init___002beaa8[];
extern void FUN_0008d388(SeqChunk *p, int a, int b, int c, int d, int e, int f);
extern void FUN_0008d2ec(SeqChunk *p);
extern void FUN_0008d298(void *p);
extern void FUN_0008d264(void *p);
extern void FUN_0008d22c(void *p);
extern void FUN_0008d1ec(void *p);
extern void FUN_0008d148(void *p);
extern void FUN_0008d114(void *p);
extern void FUN_0008d0e4(void *p, void *src);
extern void FUN_0008d0cc(void *p, void *src);
extern void FUN_000114c0(void *p, int a, int b);
extern void FUN_0008cae8(char *msg);
}

/* Initialises the sequence info record to its defaults. */
extern "C" void *FUN_0008cea4(SeqInfo *info)
{
    unsigned int i;
    int *id;
    SeqChunk *chunk;

    chunk = &info->chunk[0];
    FUN_0008d388(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008d2ec(chunk);
    chunk = &info->chunk[1];
    FUN_0008d388(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008d2ec(chunk);
    chunk = &info->chunk[2];
    FUN_0008d388(chunk, 0, 0, 0, 0, 0, 0);
    FUN_0008d2ec(chunk);
    FUN_0008d298(&info->unk3c8);
    FUN_0008d264(&info->unk3dc);
    FUN_0008d22c(&info->unk3dd);
    FUN_0008d1ec(&info->room);
    FUN_0008d148(&info->unk3a8);
    i = 0;
    id = info->ids;
    do {
        i++;
        *id++ = -1;
    } while (i < 4);
    info->ids[4] = -1;
    info->unk14 = 0;
    FUN_0008d114(info->unk18);
    FUN_0008d2ec(&info->chunk[0]);
    info->chunk[0].unkcc = 0;
    FUN_0008d2ec(&info->chunk[1]);
    FUN_0008d2ec(&info->chunk[2]);
    info->chunk[1].unkcc = 0;
    info->chunk[2].unkcc = 0;
    FUN_0008d0e4(info->chunk[0].unk108, (char *)DAT_003415a8 + 4);
    FUN_0008d0cc(info->chunk[0].unk118, (char *)DAT_003415a8 + 0x18);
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
    FUN_0008cae8(s_tADH_SeqInfo__Init___002beaa8);
    return info;
}
