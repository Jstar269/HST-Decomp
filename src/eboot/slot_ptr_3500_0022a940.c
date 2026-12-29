/* HSTMATCH module=EBOOT.BIN start=0x0022a940 end=0x0022a958 symbol=FUN_0022a940 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): returned the indexed int script variable at 0x3500, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern GameRecord *DAT_003415a8;

int *FUN_0022a940(int i)
{
    int *vars = DAT_003415a8->slots.intVars;

    return &vars[i];
}
