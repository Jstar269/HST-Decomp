/* HSTMATCH module=EBOOT.BIN start=0x0027c908 end=0x0027caa0 symbol=FUN_0027c908 lang=c99 */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern EntryPoolObj *DAT_0034a7e0;
extern PoolEntry *DAT_0034a7e4;
extern int FUN_0027dc84(EntryPoolObj *, int);
extern PoolEntry *FUN_0027dc90(int, int *);
extern int FUN_0027c774(BlendObj *, int);
extern void FUN_0027c328(BlendObj *, int, PoolEntry *);

static inline int get_index(const BlendObj *o)
{
    return o->tableIndex;
}

void FUN_0027c908(BlendObj *o, int idx)
{
    int v;
    int rem;
    int base;
    int next;
    int next_input;
    int slot;

    if (idx == o->tableIndex)
        return;
    o->tableIndex = idx;
    o->unk58 = 0;
    if (o->overrideA >= 0)
        v = o->overrideB;
    else
        v = DAT_0034a7e4[o->tableIndex].unk24;
    if (v == 0) {
        o->elapsed = -1.0f;
        o->duration = 0.0f;
        o->unk48 = &DAT_0034a7e4[o->tableIndex];
        FUN_0027c328(o, 0, o->unk48);
        return;
    }
    base = FUN_0027dc84(DAT_0034a7e0, DAT_0034a7e4[o->tableIndex].unk28);
    slot = o->overrideA;
    {
        PoolEntry *t = DAT_0034a7e4;
        float ft = t[o->tableIndex].unk2c;
        float fb = (float)base;
        rem = (int)((ft + fb) - (float)o->unk74);
        slot = slot >= 0 ? slot : t[get_index(o)].unk34;
    }
    FUN_0027dc90(slot, &next_input);
    next = FUN_0027c774(o, next_input);
    if (rem > 0) {
        PoolEntry *to = &DAT_0034a7e4[next];
        PoolEntry *from = &DAT_0034a7e4[o->tableIndex];
        o->unk48 = 0;
        FUN_0027c328(o, 1, from);
        FUN_0027c328(o, 2, to);
        o->elapsed = 0.0f;
        o->duration = (float)rem;
    } else {
        FUN_0027c908(o, next);
    }
}
