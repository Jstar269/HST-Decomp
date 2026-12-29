/* HSTMATCH module=hstp_trans_main.prx start=0x002355a4 end=0x00235654 symbol=FUN_002355a4 lang=c99 */
/* Clone of src/eboot/record_update_00226030.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: ordered saved locals; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_pane.h"

extern void FUN_00108f54();
extern void FUN_00111908();
extern void FUN_00111944();
extern void FUN_00233cac();

/* Re-places every slot of the pane through the layout helper, then shows the pane. */
void FUN_002355a4(SlotPaneScreen *screen)
{
  PaneSlotObj *pane;
  int i;
  
  pane = screen->ctx->pane;
  FUN_00111908(pane->handle);
  pane->unk90 = 0;
  pane->unk118 = 0;
  for (i = 0; i < pane->count; i++) {
    FUN_00111944(pane->handle,(int)pane->xs[i],
                 (int)pane->ys[i],0,0,1);
  }
  FUN_00108f54(pane,0);
  pane->hidden = 0;
  FUN_00233cac(pane,pane->unk90);
}
