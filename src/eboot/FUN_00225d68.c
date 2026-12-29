/* HSTMATCH module=EBOOT.BIN start=0x00225d68 end=0x00225d74 symbol=FUN_00225d68 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): forward the screen data word; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

extern void FUN_00223c04();

void FUN_00225d68(ScreenOwner *self)
{
  FUN_00223c04(self->data->unk20);
}
