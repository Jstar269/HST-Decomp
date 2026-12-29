/* HSTMATCH module=EBOOT.BIN start=0x00096178 end=0x0009619c symbol=FUN_00096178 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the shared player type; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"

extern u8 DAT_003386b8;

/* Whether a match is online and the player's byte at 0x1b4 is set. */
int FUN_00096178(SlotPlayer *self)
{
  return DAT_003386b8 != 0 && self->unk1b4 != 0;
}
