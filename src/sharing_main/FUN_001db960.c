/* HSTMATCH module=hstp_trans_main.prx start=0x001db960 end=0x001db96c symbol=FUN_001db960 lang=c99 */
/* Clone of src/eboot/FUN_001cd284.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the name panel flag; exact match verified; names and types await human review. */
#include "hst/name_box_owner.h"

#include "hst/types.h"

u8 FUN_001db960(NameBoxOwner *self)
{
  return self->panel->unk90;
}
