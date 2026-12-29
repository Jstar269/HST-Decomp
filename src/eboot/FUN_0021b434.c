/* HSTMATCH module=EBOOT.BIN start=0x0021b434 end=0x0021b478 symbol=FUN_0021b434 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the pane flag and mode context; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"

extern PaneContext *FUN_0022cd60(void);
extern void FUN_001031e8(PaneBase *self);

/* Runs the base action only while the pane is not hidden and the mode context field is 0. */
void FUN_0021b434(PaneBase *self)
{
  if (self->hidden != 0)
    return;
  if (FUN_0022cd60()->unk138 != 0)
    return;
  FUN_001031e8(self);
}
