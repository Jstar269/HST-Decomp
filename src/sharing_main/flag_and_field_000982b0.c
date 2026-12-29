/* HSTMATCH module=hstp_trans_main.prx start=0x000982b0 end=0x000982d4 symbol=FUN_000982b0 lang=c99 */
/* Clone of src/eboot/flag_and_field_00096178.c (hstclone.py tag c170007): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the shared player type; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/player_record.h"

extern u8 DAT_003e19f8;

/* Whether a match is online and the player's byte at 0x1b4 is set. */
int FUN_000982b0(SlotPlayer *self)
{
  return DAT_003e19f8 != 0 && self->unk1b4 != 0;
}
