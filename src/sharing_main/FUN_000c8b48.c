/* HSTMATCH module=hstp_trans_main.prx start=0x000c8b48 end=0x000c8b50 symbol=FUN_000c8b48 lang=c99 */
/* Clone of src/eboot/FUN_000c50c4.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the online game comes from its shared header; exact match verified; names and types await human review. */
#include "hst/online_game.h"

extern void FUN_00297820(OnlineLink *link);

void FUN_000c8b48(OnlineGame *self)
{
  FUN_00297820(self->link);
}
