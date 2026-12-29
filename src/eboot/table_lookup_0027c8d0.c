/* HSTMATCH module=EBOOT.BIN start=0x0027c8d0 end=0x0027c908 symbol=FUN_0027c8d0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the camera slot array after testing the override; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern PoolEntry *DAT_0034a7e4;

int FUN_0027c8d0(BlendObj *self, int slot)
{
    int x = self->overrideA;
    if (x >= 0)
        return x;
    return DAT_0034a7e4[self->tableIndex].slots[slot];
}
