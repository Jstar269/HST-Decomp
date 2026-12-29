/* HSTMATCH module=hstp_trans_main.prx start=0x0022a9a8 end=0x0022a9ec symbol=FUN_0022a9a8 lang=c99 */
/* Clone of src/eboot/FUN_0021b434.c (hstclone.py tag c192707): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the pane flag and mode context; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"

extern PaneContext *FUN_0023ce60(void);
extern void FUN_00108aec(PaneBase *self);

/* Runs the base action only while the pane is not hidden and the mode context field is 0. */
void FUN_0022a9a8(PaneBase *self)
{
  if (self->hidden != 0)
    return;
  if (FUN_0023ce60()->unk138 != 0)
    return;
  FUN_00108aec(self);
}
