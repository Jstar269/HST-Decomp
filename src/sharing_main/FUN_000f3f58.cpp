/* HSTMATCH module=hstp_trans_main.prx start=0x000f3f58 end=0x000f3f98 symbol=FUN_000f3f58 lang=c++ */
/* Clone of src/eboot/FUN_000ee890.cpp (hstclone.py tag c39): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" {
extern void FUN_00108f54(PaneBase *, int);
}
/* Virtual view of a PaneLayer: slot 1 takes a hidden flag. */
struct LayerV { virtual void v0(); virtual void SetHidden(int hidden); };

/* Shows the replay pane without its last layer. */
extern "C" void FUN_000f3f58(ReplayPane *pane)
{
  FUN_00108f54(&pane->base,0);
  pane->base.hidden = 0;
  ((LayerV *)pane->layer[4])->SetHidden(1);
}
