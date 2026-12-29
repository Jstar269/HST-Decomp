/* HSTMATCH module=hstp_trans_main.prx start=0x001c221c end=0x001c2248 symbol=FUN_001c221c lang=c99 */
/* Clone of src/eboot/stop_if_nonneg_001b40d8.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): test and pass the signed slot handle; exact match verified; names and types await human review. */

#include "hst/slot_table.h"

extern void FUN_000637a8(int, int);

void FUN_001c221c(SlotTable **self)
{
  if ((*self)->unk7ac >= 0) {
    FUN_000637a8((*self)->unk7ac, 1);
  }
}
