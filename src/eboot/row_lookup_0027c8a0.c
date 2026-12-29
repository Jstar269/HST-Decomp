/* HSTMATCH module=EBOOT.BIN start=0x0027c8a0 end=0x0027c8d0 symbol=FUN_0027c8a0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read the pool entry override; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern PoolEntry *DAT_0034a7e4;

/* Returns overrideB when overrideA is set, else a field of the 64-byte table entry at tableIndex. */
int FUN_0027c8a0(BlendObj *self)
{
  if (self->overrideA >= 0) {
    return self->overrideB;
  }
  int idx = self->tableIndex;
  return DAT_0034a7e4[idx].unk24;
}
