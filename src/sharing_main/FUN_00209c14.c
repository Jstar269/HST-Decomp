/* HSTMATCH module=hstp_trans_main.prx start=0x00209c14 end=0x00209c3c symbol=FUN_00209c14 lang=c99 */
/* Clone of src/eboot/FUN_001fb4fc.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; the table is an array of player records; the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_panel.h"
#include "hst/player_setup.h"

extern PlayerSetup DAT_003eaaf0[];

bool FUN_00209c14(SlotPanel *self)
{
  return DAT_003eaaf0[self->player].unk104 != 0;
}
