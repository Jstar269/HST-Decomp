/* HSTMATCH module=hstp_trans_main.prx start=0x00239f3c end=0x00239f98 symbol=FUN_00239f3c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): returned the indexed float script variable at 0x3900, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
#include "hst/game_record.h"

extern void FUN_00239f10();
extern const char DAT_0039af44[], DAT_0039af70[], DAT_0039afa8[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, DAT_0039af70, DAT_0039afa8, line); for (;;) {} } } while (0)
extern GameRecord *DAT_003ea8e8;

float *FUN_00239f3c(int i)
{
    HST_ASSERT(i >= 0 && i < 256, 61);
    float *vars = DAT_003ea8e8->slots.floatVars;

    return &vars[i];
}
