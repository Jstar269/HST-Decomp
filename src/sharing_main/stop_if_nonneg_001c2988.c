/* HSTMATCH module=hstp_trans_main.prx start=0x001c2988 end=0x001c29b4 symbol=FUN_001c2988 lang=c99 */
/* Clone of src/eboot/stop_if_nonneg_001b492c.c (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): test and pass the signed slot handle; exact match verified; names and types await human review. */

#include "hst/slot_table.h"

extern void FUN_000637a8(int, int);

void FUN_001c2988(SlotTable **self)
{
  if ((*self)->unk7c4 >= 0) {
    FUN_000637a8((*self)->unk7c4, 1);
  }
}
