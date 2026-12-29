/* HSTMATCH module=hstp_trans_main.prx start=0x001939e0 end=0x001939ec symbol=FUN_001939e0 lang=c99 */
/* Clone of src/eboot/FUN_00187294.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): write the character selection panel flag; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

void FUN_001939e0(ChrSelScreen *self,u8 param_2)
{
  self->panel->unk12d = param_2;
}
