/* HSTMATCH module=EBOOT.BIN start=0x0022a98c end=0x0022a9a8 symbol=FUN_0022a98c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): returned the indexed float script variable at 0xe454, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
#include "hst/state_owner.h"

extern RequestFlags *DAT_003415a8;

float *FUN_0022a98c(int i)
{
    float *vars = DAT_003415a8->floatVars;

    return &vars[i];
}
