/* HSTMATCH module=hstp_trans_main.prx start=0x001f4118 end=0x001f4168 symbol=FUN_001f4118 lang=c99 */
/* Clone of src/eboot/notify_items_001e5f00.c (hstclone.py tag u5fr1s) corrected by an AI agent (Codex, gpt-6.3-astra): notified each occupied result grid handle, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_00108f54(int, int);

void FUN_001f4118(ResultScene *self)
{
    int i;
    for (i = 0; i < RESULT_GRID_COUNT; i++) {
        int item = self->grid[i];
        if (item != 0) {
            FUN_00108f54(item, 1);
        }
    }
}
