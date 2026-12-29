/* HSTMATCH module=EBOOT.BIN start=0x000f075c end=0x000f0938 symbol=FUN_000f075c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the item definitions and the initial heights are indexed; exact match verified; names and types await human review. */
#include "hst/ingame_panes.h"

extern PaneItemDef DAT_002d73f8[];
extern int *DAT_00338b44;

extern int FUN_000de208(int *, int);
extern int FUN_000de238(int *, int);
extern int FUN_000de268(int *, int);
extern int FUN_000de298(int *, int);
extern void FUN_000ffb3c(PaneQuad *, int);

/* Set up both slots of the ace pane: colour, shown number and vertical position of each item pair. */
void FUN_000f075c(AcePane *pane)
{
  int i;
  PaneQuad *p;
  int base;
  short top;
  short old;
  short d;

  for (i = 0; i < 2; i++) {
    FUN_000ffb3c(pane->item[i], 0);
    pane->item[i]->color = 0x80808080;
    base = DAT_002d73f8[i].value;
    if (FUN_000de208(DAT_00338b44, i) != 0) {
      p = pane->item[i];
      p->value = base;
      p->base = base;
    } else if (FUN_000de238(DAT_00338b44, i) != 0) {
      p = pane->item[i];
      p->value = base + 1;
      p->base = base + 1;
    } else if (FUN_000de268(DAT_00338b44, i) != 0) {
      p = pane->item[i];
      p->value = base + 2;
      p->base = base + 2;
    } else {
      FUN_000ffb3c(pane->item[i], 1);
      pane->item[i]->color = 0x808080;
    }
    FUN_000ffb3c(pane->item[i + 2], 0);
    pane->item[i + 2]->color = 0x80808080;
    if (FUN_000de298(DAT_00338b44, i) != 0) {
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
      FUN_000ffb3c(pane->item[i + 2], 1);
      pane->item[i + 2]->color = 0x808080;
    }
  }
}
