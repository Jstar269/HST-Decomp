/* HSTMATCH module=EBOOT.BIN start=0x001b40d8 end=0x001b4104 symbol=FUN_001b40d8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): test and pass the signed slot handle; exact match verified; names and types await human review. */

#include "hst/slot_table.h"

extern void FUN_000628e4(int, int);

void FUN_001b40d8(SlotTable **self)
{
  if ((*self)->unk7ac >= 0) {
    FUN_000628e4((*self)->unk7ac, 1);
  }
}
