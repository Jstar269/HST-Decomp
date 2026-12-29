/* HSTMATCH module=EBOOT.BIN start=0x001ef2e0 end=0x001ef2ec symbol=FUN_001ef2e0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): use PrizeScreen and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/prize_screen.h"

u32 FUN_001ef2e0(PrizeScreen *self)
{
  return (u32)self->inner->unk90;
}
