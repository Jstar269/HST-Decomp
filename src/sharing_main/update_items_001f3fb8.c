/* HSTMATCH module=hstp_trans_main.prx start=0x001f3fb8 end=0x001f4008 symbol=FUN_001f3fb8 lang=c99 */
/* Clone of src/eboot/update_items_001e5da0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: declaration order; readability pass; exact match verified; names and types await human review. */
#include "hst/result_widgets.h"

extern void FUN_00108558(ResultWidget *);

/* Set every widget's field 0x60 to 350.0f and notify it. */
void FUN_001f3fb8(ResultWidgetTable *table)
{
    int i;
    for (i = 0; i < RESULT_WIDGET_COUNT; i++) {
        ResultWidget *widget = table->widget[i];
        widget->unk60 = 350.0f;
        FUN_00108558(table->widget[i]);
    }
}
