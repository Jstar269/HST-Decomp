/* HSTMATCH module=EBOOT.BIN start=0x001fb4fc end=0x001fb524 symbol=FUN_001fb4fc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; the table is an array of player records; the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_panel.h"
#include "hst/player_setup.h"

extern PlayerSetup DAT_003417b8[];

bool FUN_001fb4fc(SlotPanel *self)
{
  return DAT_003417b8[self->player].unk104 != 0;
}
