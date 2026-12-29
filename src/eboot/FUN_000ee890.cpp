/* HSTMATCH module=EBOOT.BIN start=0x000ee890 end=0x000ee8d0 symbol=FUN_000ee890 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" {
extern void FUN_00103628(PaneBase *, int);
}
/* Virtual view of a PaneLayer: slot 1 takes a hidden flag. */
struct LayerV { virtual void v0(); virtual void SetHidden(int hidden); };

/* Shows the replay pane without its last layer. */
extern "C" void FUN_000ee890(ReplayPane *pane)
{
  FUN_00103628(&pane->base,0);
  pane->base.hidden = 0;
  ((LayerV *)pane->layer[4])->SetHidden(1);
}
