/* HSTMATCH module=EBOOT.BIN start=0x0021d340 end=0x0021d3c0 symbol=FUN_0021d340 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5/v17) corrected by an AI agent (Codex, gpt-6.3-astra): walked the pane layer pointers and indexed the selected layer directly, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array; corrected by an AI agent (Claude Code, claude-opus-5-6): call the argument of slot 1 hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/parts_pane.h"

/* Virtual view of a PartsLayer: slot 1 takes an int (called with 1 for every layer, then 0 for the selected one). */
struct LayerV { virtual void d0(); virtual void SetHidden(int hidden); };

/* Selects layer `selected`: hides all layers, then shows the selected one. */
extern "C" void FUN_0021d340(PartsPane *self, int selected)
{
  LayerV *layer;
  int i;

  self->selected = selected;
  for (i = 0; i < PARTS_LAYER_COUNT; i++)
    ((LayerV *)self->layer.item[i])->SetHidden(1);
  layer = (LayerV *)self->layer.item[self->selected];
  layer->SetHidden(0);
}
