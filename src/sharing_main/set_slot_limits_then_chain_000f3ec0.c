/* HSTMATCH module=hstp_trans_main.prx start=0x000f3ec0 end=0x000f3f28 symbol=FUN_000f3ec0 lang=c99 */
/* Clone of src/eboot/set_slot_limits_then_chain_000ee7f8.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: FUN_00109024 call regained its dropped second argument (0); readability pass; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern void FUN_000f3f58(ReplayPane *);
extern void FUN_00108dac(ReplayPane *);
extern void FUN_00109024(ReplayPane *, int);

/* If the replay pane is hidden, pushes layers 0-3 to the offsets (-24, +24, -24, +24),
   then shows the pane. */
void FUN_000f3ec0(ReplayPane *pane)
{
  PaneLayer *layer1;
  PaneLayer *layer2;
  PaneLayer *layer3;

  if (pane->base.hidden != 0) {
    layer1 = pane->layer[1];
    layer2 = pane->layer[2];
    layer3 = pane->layer[3];
    pane->layer[0]->offset = -24.0f;
    layer1->offset = 24.0f;
    layer2->offset = -24.0f;
    layer3->offset = 24.0f;
    FUN_00108dac(pane);
  }
  FUN_000f3f58(pane);
  FUN_00109024(pane, 0);
}
