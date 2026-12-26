/* HSTMATCH module=hstp_trans_main.prx start=0x0028dc78 end=0x0028de10 symbol=FUN_0028dc78 lang=c99 */
/* Clone of src/eboot/blend_select_entry_0027c908.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern EntryPoolObj *DAT_003f3b10;
extern PoolEntry *DAT_003f3b14;
extern int FUN_0028f054(EntryPoolObj *, int);
extern PoolEntry *FUN_0028f060(int, int *);
extern int FUN_0028dae4(BlendObj *, int);
extern void FUN_0028d698(BlendObj *, int, PoolEntry *);

static inline int get_index(const BlendObj *o)
{
    return o->tableIndex;
}

void FUN_0028dc78(BlendObj *o, int idx)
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
        v = DAT_003f3b14[o->tableIndex].unk24;
    if (v == 0) {
        o->elapsed = -1.0f;
        o->duration = 0.0f;
        o->keys[0] = &DAT_003f3b14[o->tableIndex];
        FUN_0028d698(o, 0, o->keys[0]);
        return;
    }
    base = FUN_0028f054(DAT_003f3b10, DAT_003f3b14[o->tableIndex].unk28);
    slot = o->overrideA;
    {
        PoolEntry *t = DAT_003f3b14;
        float ft = t[o->tableIndex].unk2c;
        float fb = (float)base;
        rem = (int)((ft + fb) - (float)o->unk74);
        slot = slot >= 0 ? slot : t[get_index(o)].unk34;
    }
    FUN_0028f060(slot, &next_input);
    next = FUN_0028dae4(o, next_input);
    if (rem > 0) {
        PoolEntry *to = &DAT_003f3b14[next];
        PoolEntry *from = &DAT_003f3b14[o->tableIndex];
        o->keys[0] = 0;
        FUN_0028d698(o, 1, from);
        FUN_0028d698(o, 2, to);
        o->elapsed = 0.0f;
        o->duration = (float)rem;
    } else {
        FUN_0028dc78(o, next);
    }
}
