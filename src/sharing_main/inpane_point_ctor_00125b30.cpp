/* HSTMATCH module=hstp_trans_main.prx start=0x00125b30 end=0x00125c58 symbol=FUN_00125b30 lang=c++ */
/* Clone of src/eboot/inpane_point_ctor_0011a95c.cpp (hstclone.py tag c145607) corrected by an AI agent (Codex, gpt-6.3-astra): walked the point pane layers and items with PaneItemDef rows; corrected by an AI agent (Claude Code, claude-opus-5-6): index the layer and item arrays in plain loops; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

typedef struct PointPane {
  void *pane;
  PaneLayer *layers[7];
  PaneItem *items[35];
} PointPane;

extern "C" char DAT_00380c3c[];
extern "C" char DAT_002d16cc[];
extern "C" char *const DAT_0038108c;
extern "C" char *DAT_00380ca4[];
extern "C" PaneItemDef DAT_00380ed8[];
extern "C" void FUN_000143b0(char *, char *, char *, char *);
extern "C" void *FUN_00000bcc(int);
extern "C" void *FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, char *, int);
extern "C" void FUN_00108e6c(float, void *);
extern "C" void FUN_001090f4(void *, int);
extern "C" PaneLayer *FUN_00109304(void *, char *, int);
extern "C" PaneItem *FUN_00108124(PaneLayer *, char *);

extern "C" PointPane *FUN_00125b30(PointPane *self)
{
  char path[256];
  void *pane;

  FUN_000143b0(path, DAT_00380c3c, DAT_002d16cc, DAT_0038108c);
  pane = FUN_00000bcc(0x54);
  if (pane != 0) {
    pane = FUN_0010873c(pane);
  }
  self->pane = pane;
  FUN_00109a44(pane, path, 0);
  FUN_00108e6c(3099.0f, self->pane);
  FUN_001090f4(self->pane, -4096);
  for (int i = 0; i < 7; i++) {
    self->layers[i] = FUN_00109304(self->pane, DAT_00380ca4[i], 0);
  }
  for (int i = 0; i < 35; i++) {
    PaneItemDef *def = &DAT_00380ed8[i];
    PaneItem *item = FUN_00108124(self->layers[def->layer], def->name);
    self->items[i] = item;
    def->value = item->unk24;
  }
  return self;
}
