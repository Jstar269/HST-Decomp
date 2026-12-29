/* HSTMATCH module=hstp_trans_main.prx start=0x000f5e24 end=0x000f6000 symbol=FUN_000f5e24 lang=c99 */
/* Reconstruction by an AI agent: clone of the source of render_params_setup_000f075c.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the item definitions and the initial heights are indexed; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern PaneItemDef DAT_0037e1d0[];
extern int *DAT_003e1e84;

extern int FUN_000e23f4(int *, int);
extern int FUN_000e2424(int *, int);
extern int FUN_000e2454(int *, int);
extern int FUN_000e2484(int *, int);
extern void FUN_00105470(PaneQuad *, int);

/* Set up both slots of the ace pane: colour, shown number and vertical position of each item pair. */
void FUN_000f5e24(AcePane *pane)
{
  int i;
  PaneQuad *p;
  int base;
  short top;
  short old;
  short d;

  for (i = 0; i < 2; i++) {
    FUN_00105470(pane->item[i], 0);
    pane->item[i]->color = 0x80808080;
    base = DAT_0037e1d0[i].value;
    if (FUN_000e23f4(DAT_003e1e84, i) != 0) {
      p = pane->item[i];
      p->value = base;
      p->base = base;
    } else if (FUN_000e2424(DAT_003e1e84, i) != 0) {
      p = pane->item[i];
      p->value = base + 1;
      p->base = base + 1;
    } else if (FUN_000e2454(DAT_003e1e84, i) != 0) {
      p = pane->item[i];
      p->value = base + 2;
      p->base = base + 2;
    } else {
      FUN_00105470(pane->item[i], 1);
      pane->item[i]->color = 0x808080;
    }
    FUN_00105470(pane->item[i + 2], 0);
    pane->item[i + 2]->color = 0x80808080;
    if (FUN_000e2484(DAT_003e1e84, i) != 0) {
      p = pane->item[i + 2];
      p->value = base + 3;
      p->base = base + 3;
      if ((pane->item[i]->flags & 3) != 0) {
        PaneQuad *q = pane->item[i + 2];
        top = (short)(int)pane->item_y[i];
        old = q->y0;
        q->y0 = top;
        d = top - old;
        q->y1 = q->y1 + d;
      } else {
        PaneQuad *q = pane->item[i + 2];
        top = (short)(int)pane->item_y[i + 2];
        old = q->y0;
        q->y0 = top;
        d = top - old;
        q->y1 = q->y1 + d;
      }
    } else {
      FUN_00105470(pane->item[i + 2], 1);
      pane->item[i + 2]->color = 0x808080;
    }
  }
}
