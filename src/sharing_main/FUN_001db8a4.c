/* HSTMATCH module=hstp_trans_main.prx start=0x001db8a4 end=0x001db8b8 symbol=FUN_001db8a4 lang=c99 */
/* Clone of src/eboot/FUN_001cd13c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): test the state in the name panel, and by an AI agent (Claude Code, claude-opus-5-6): read the state through the panel type; exact match verified; names and types await human review. */
#include "hst/name_box_owner.h"

#include "hst/types.h"

bool FUN_001db8a4(NameBoxOwner *self)
{
  return self->panel->state == 3;
}
