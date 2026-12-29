/* HSTMATCH module=hstp_trans_main.prx start=0x001f4008 end=0x001f4054 symbol=FUN_001f4008 lang=c99 */
/* Clone of src/eboot/FUN_001e5df0.c (hstclone.py tag u5cr3s) corrected by an AI agent (Codex, gpt-6.3-astra): advance the pointer to each result widget, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/result_widgets.h"

extern void FUN_00108558();

/* Clear field 0x60 of every widget and notify it. */
void FUN_001f4008(ResultWidgetTable *table)
{
  int i;

  for (i = 0; i < RESULT_WIDGET_COUNT; i++) {
    table->widget[i]->unk60 = 0;
    FUN_00108558(table->widget[i]);
  }
}
