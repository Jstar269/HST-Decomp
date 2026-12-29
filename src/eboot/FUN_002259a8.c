/* HSTMATCH module=EBOOT.BIN start=0x002259a8 end=0x002259b4 symbol=FUN_002259a8 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): read the screen data word; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u32 FUN_002259a8(ScreenOwner *self)
{
  return self->data->unk2c;
}
