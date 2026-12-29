/* HSTMATCH module=EBOOT.BIN start=0x0022a958 end=0x0022a970 symbol=FUN_0022a958 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): returned the indexed float script variable at 0x3900, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

float *FUN_0022a958(int i)
{
    float *vars = DAT_003415a8->slots.floatVars;

    return &vars[i];
}
