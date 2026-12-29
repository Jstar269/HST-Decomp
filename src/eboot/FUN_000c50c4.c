/* HSTMATCH module=EBOOT.BIN start=0x000c50c4 end=0x000c50cc symbol=FUN_000c50c4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the online game comes from its shared header; exact match verified; names and types await human review. */
#include "hst/online_game.h"

extern void FUN_002861e0(OnlineLink *link);

void FUN_000c50c4(OnlineGame *self)
{
  FUN_002861e0(self->link);
}
