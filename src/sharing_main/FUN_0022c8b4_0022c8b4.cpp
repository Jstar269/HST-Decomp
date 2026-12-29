/* HSTMATCH module=hstp_trans_main.prx start=0x0022c8b4 end=0x0022c934 symbol=FUN_0022c8b4 lang=c++ */
/* Clone of src/eboot/FUN_0021d340_0021d340.cpp (hstclone.py tag u5cr1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): walk the three layers of PartsPane, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array; corrected by an AI agent (Claude Code, claude-opus-5-6): call the argument of slot 1 hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/parts_pane.h"

struct LayerV { virtual void d0(); virtual void SetHidden(int hidden); };

extern "C" void FUN_0022c8b4(PartsPane *self, int selected)
{
  LayerV *layer;
  int i;
  self->selected = selected;
  for (i = 0; i < PARTS_LAYER_COUNT; i++)
    ((LayerV *)self->layer.item[i])->SetHidden(1);
  layer = (LayerV *)self->layer.item[self->selected];
  layer->SetHidden(0);
}
