/* HSTMATCH module=EBOOT.BIN start=0x00187294 end=0x001872a0 symbol=FUN_00187294 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): write the character selection panel flag; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

void FUN_00187294(ChrSelScreen *self,u8 param_2)
{
  self->panel->unk12d = param_2;
}
