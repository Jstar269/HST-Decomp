/* HSTMATCH module=hstp_trans_main.prx start=0x0022c96c end=0x0022c9ec symbol=FUN_0022c96c lang=c++ */
/* Clone of src/eboot/FUN_0021d3f8_0021d3f8.cpp (hstclone.py tag u5cr1s) corrected by an AI agent (Codex, gpt-6.3-astra): walked the pane layer pointers and indexed the selected layer directly, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array, and call the flag of the pane hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/parts_pane.h"

/* Virtual view of a PartsLayer: slot 1 takes an int (called with 1 for every layer, then 0 for the selected one). */
struct LayerV { virtual void d0(); virtual void SetHidden(int hidden); };

/* Shows the pane with the selected layer only. */
extern "C" void FUN_0022c96c(PartsPane *self)
{
  LayerV *layer;
  int i;

  for (i = 0; i < PARTS_LAYER_COUNT; i++)
    ((LayerV *)self->layer.item[i])->SetHidden(1);
  layer = (LayerV *)self->layer.item[self->selected];
  layer->SetHidden(0);
  self->base.hidden = 0;
}
