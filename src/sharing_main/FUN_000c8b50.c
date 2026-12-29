/* HSTMATCH module=hstp_trans_main.prx start=0x000c8b50 end=0x000c8b84 symbol=FUN_000c8b50 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the online game comes from its shared header; exact match verified; names and types await human review. */
#include "hst/online_game.h"

extern void *DAT_003e1e04;
extern int FUN_000be1f4(void *);
extern void FUN_00297918(OnlineLink *link);

void FUN_000c8b50(OnlineGame *self)
{
  FUN_00297918(self->link);
  if (DAT_003e1e04) {
    FUN_000be1f4(DAT_003e1e04);
  }
}
