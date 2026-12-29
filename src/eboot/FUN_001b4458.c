/* HSTMATCH module=EBOOT.BIN start=0x001b4458 end=0x001b4464 symbol=FUN_001b4458 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the referenced SlotTable member; exact match verified; names and types await human review. */
#include "hst/slot_table.h"

u32 FUN_001b4458(SlotTable **ref)
{
  return (*ref)->unk7b8;
}
