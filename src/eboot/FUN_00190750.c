/* HSTMATCH module=EBOOT.BIN start=0x00190750 end=0x0019075c symbol=FUN_00190750 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): read the menu byte; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

u8 FUN_00190750(MenuDataOwner *self)
{
  return self->data->unkae;
}
