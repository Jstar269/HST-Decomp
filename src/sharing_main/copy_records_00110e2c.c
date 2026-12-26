/* HSTMATCH module=hstp_trans_main.prx start=0x00110e2c end=0x00110f4c symbol=FUN_00110e2c lang=c99 */
/* Reconstruction by an AI agent: port of copy_records_0010b06c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
extern void FUN_00110f4c(const char *, ...);
#include "hst/mode_list.h"

#define COPY_COUNT 3 /* number of record copies registered */
#define COPY_ID_BASE 0x2c /* id given to the first copy; later copies count up */

/* Item description record (36 bytes). */
struct ItemSpec {
    int unk00;
    int unk04;
    int unk08;
    int id;             /* 0x0c */
    short unk10;
    short unk12;
    short unk14;
    short unk16;
    short unk18;
    short pad1a;
    int unk1c;
    int unk20;
};
extern void FUN_00107008(ModeList *, struct ItemSpec *, int);
extern void FUN_001055d8(ModeItem *);
#pragma opt_unroll_loops off
#pragma opt_strength_reduction off

/* Register COPY_COUNT copies of `spec` (numbered ids), then refresh every item. */
static inline int ItemCount(const ModeList *list)
{
    return list->item_count;
}

void FUN_00110e2c(ModeList *self, struct ItemSpec *spec)
{
    struct ItemSpec copies[COPY_COUNT];
    unsigned int i;
    struct ItemSpec *dst;
    int j;

    for (i = 0, dst = copies; i < COPY_COUNT; i++, dst++) {
        dst->unk00 = spec->unk00;
        dst->unk04 = spec->unk04;
        dst->unk08 = spec->unk08;
        dst->id = spec->id;
        dst->unk10 = spec->unk10;
        dst->unk12 = spec->unk12;
        dst->unk14 = spec->unk14;
        dst->unk16 = spec->unk16;
        dst->unk18 = spec->unk18;
        dst->unk1c = spec->unk1c;
        dst->unk20 = spec->unk20;
        dst->id = i + COPY_ID_BASE;
    }
    FUN_00107008(self, copies, COPY_COUNT);
    for (j = 0; j < ItemCount(self); j++) {
        if (!(j >= 0 && j < self->item_count)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); for (;;) {} }
        FUN_001055d8(self->items[j]);
    }
}
