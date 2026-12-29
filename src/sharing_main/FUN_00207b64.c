/* HSTMATCH module=hstp_trans_main.prx start=0x00207b64 end=0x00207b70 symbol=FUN_00207b64 lang=c99 */
/* Clone of src/eboot/FUN_001f94ac.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/slot_panel.h"

extern void FUN_001f5e7c(void *page, int on);

void FUN_00207b64(SlotPanel *self)
{
  FUN_001f5e7c(self->unk510, 1);
}
