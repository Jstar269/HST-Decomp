/* HSTMATCH module=hstp_trans_main.prx start=0x0019cf60 end=0x0019cf6c symbol=FUN_0019cf60 lang=c99 */
/* Clone of src/eboot/FUN_00190750.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the menu byte; exact match verified; names and types await human review. */
#include "hst/chrsel_screen.h"

#include "hst/types.h"

u8 FUN_0019cf60(MenuDataOwner *self)
{
  return self->data->unkae;
}
