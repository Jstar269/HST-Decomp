/* HSTMATCH module=EBOOT.BIN start=0x000c50cc end=0x000c5100 symbol=FUN_000c50cc lang=c99 */
/* Clone of src/sharing_main/FUN_000c8b50.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the online game comes from its shared header; exact match verified; names and types await human review. */
#include "hst/online_game.h"

extern void *DAT_00338ac4;
extern int FUN_000bae04(void *);
extern void FUN_002862a8(OnlineLink *link);

void FUN_000c50cc(OnlineGame *self)
{
  FUN_002862a8(self->link);
  if (DAT_00338ac4) {
    FUN_000bae04(DAT_00338ac4);
  }
}
