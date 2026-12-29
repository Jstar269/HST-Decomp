/* HSTMATCH module=EBOOT.BIN start=0x001ea8c4 end=0x001ea8d0 symbol=FUN_001ea8c4 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the match name display flag; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

#include "hst/types.h"

void FUN_001ea8c4(MatchNameDisplay **self,u8 param_2)
{
  (*self)->lastSetOnly = param_2;
}
