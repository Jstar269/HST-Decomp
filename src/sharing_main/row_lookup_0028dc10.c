/* HSTMATCH module=hstp_trans_main.prx start=0x0028dc10 end=0x0028dc40 symbol=FUN_0028dc10 lang=c99 */
/* Clone of src/eboot/row_lookup_0027c8a0.c (hstclone.py tag c170007): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the pool entry override; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern PoolEntry *DAT_003f3b14;

/* Returns overrideB when overrideA is set, else a field of the 64-byte table entry at tableIndex. */
int FUN_0028dc10(BlendObj *self)
{
  if (self->overrideA >= 0) {
    return self->overrideB;
  }
  int idx = self->tableIndex;
  return DAT_003f3b14[idx].unk24;
}
