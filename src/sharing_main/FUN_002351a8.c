/* HSTMATCH module=hstp_trans_main.prx start=0x002351a8 end=0x002351b4 symbol=FUN_002351a8 lang=c99 */
/* Clone of src/eboot/FUN_00225c34.c (hstclone.py tag u4r3s) corrected by an AI agent (Codex, gpt-6.3-astra): use ModeObj and the owned member directly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_parts.h"

extern void FUN_0022ab4c();

void FUN_002351a8(ModeObj *self)
{
  FUN_0022ab4c(self->parts->part08);
}
