/* HSTMATCH module=EBOOT.BIN start=0x00226118 end=0x00226128 symbol=FUN_00226118 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): follow the screen data link; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u32 FUN_00226118(ScreenOwner *self)
{
  return self->data->link->unk90;
}
