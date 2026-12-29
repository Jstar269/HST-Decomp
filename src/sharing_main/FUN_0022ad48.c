/* HSTMATCH module=hstp_trans_main.prx start=0x0022ad48 end=0x0022ad74 symbol=FUN_0022ad48 lang=c99 */
/* Clone of src/eboot/FUN_000eecc4.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern void FUN_00108f54(PaneBase *, int);

/* Shows the pane. */
void FUN_0022ad48(PaneBase *pane)
{
  FUN_00108f54(pane,0);
  pane->hidden = 0;
}
