/* HSTMATCH module=EBOOT.BIN start=0x001e5f00 end=0x001e5f50 symbol=FUN_001e5f00 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): notified each occupied result grid handle, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_00103628(int, int);

void FUN_001e5f00(ResultScene *self)
{
    int i;
    for (i = 0; i < RESULT_GRID_COUNT; i++) {
        int item = self->grid[i];
        if (item != 0) {
            FUN_00103628(item, 1);
        }
    }
}
