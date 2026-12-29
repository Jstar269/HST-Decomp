/* HSTMATCH module=EBOOT.BIN start=0x001e5df0 end=0x001e5e3c symbol=FUN_001e5df0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): advance the pointer to each result widget, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/result_widgets.h"

extern void FUN_00102c54();

/* Clear field 0x60 of every widget and notify it. */
void FUN_001e5df0(ResultWidgetTable *table)
{
  int i;

  for (i = 0; i < RESULT_WIDGET_COUNT; i++) {
    table->widget[i]->unk60 = 0;
    FUN_00102c54(table->widget[i]);
  }
}
