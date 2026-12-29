/* HSTMATCH module=EBOOT.BIN start=0x0011a95c end=0x0011aa84 symbol=FUN_0011a95c lang=c++ */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): walked the point pane layers and items with PaneItemDef rows; corrected by an AI agent (Claude Code, claude-opus-5-6): index the layer and item arrays in plain loops; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

typedef struct PointPane {
  void *pane;
  PaneLayer *layers[7];
  PaneItem *items[35];
} PointPane;

extern "C" char DAT_002d9c5c[];
extern "C" char DAT_002c12ec[];
extern "C" char *const DAT_002da0ac;
extern "C" char *DAT_002d9cc4[];
extern "C" PaneItemDef DAT_002d9ef8[];
extern "C" void FUN_000143b0(char *, char *, char *, char *);
extern "C" void *FUN_00000bcc(int);
extern "C" void *FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, char *, int);
extern "C" void FUN_00103540(float, void *);
extern "C" void FUN_001037c8(void *, int);
extern "C" PaneLayer *FUN_001039d8(void *, char *, int);
extern "C" PaneItem *FUN_001026b8(PaneLayer *, char *);

extern "C" PointPane *FUN_0011a95c(PointPane *self)
{
  char path[256];
  void *pane;

  FUN_000143b0(path, DAT_002d9c5c, DAT_002c12ec, DAT_002da0ac);
  pane = FUN_00000bcc(0x54);
  if (pane != 0) {
    pane = FUN_00102e38(pane);
  }
  self->pane = pane;
  FUN_00104118(pane, path, 0);
  FUN_00103540(3099.0f, self->pane);
  FUN_001037c8(self->pane, -4096);
  for (int i = 0; i < 7; i++) {
    self->layers[i] = FUN_001039d8(self->pane, DAT_002d9cc4[i], 0);
  }
  for (int i = 0; i < 35; i++) {
    PaneItemDef *def = &DAT_002d9ef8[i];
    PaneItem *item = FUN_001026b8(self->layers[def->layer], def->name);
    self->items[i] = item;
    def->value = item->unk24;
  }
  return self;
}
