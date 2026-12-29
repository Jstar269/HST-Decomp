/* HSTMATCH module=hstp_trans_main.prx start=0x0028dc40 end=0x0028dc78 symbol=FUN_0028dc40 lang=c99 */
/* Clone of src/eboot/table_lookup_0027c8d0.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): index the camera slot array after testing the override; exact match verified; names and types await human review. */
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"

extern PoolEntry *DAT_003f3b14;

int FUN_0028dc40(BlendObj *self, int slot)
{
    int x = self->overrideA;
    if (x >= 0)
        return x;
    return DAT_003f3b14[self->tableIndex].slots[slot];
}
