/* HSTMATCH module=hstp_trans_main.prx start=0x00209c04 end=0x00209c14 symbol=FUN_00209c04 lang=c99 */
/* Clone of src/eboot/FUN_001fb4ec.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_panel.h"

bool FUN_00209c04(SlotPanel *self)
{
  return self->handle == -1;
}
