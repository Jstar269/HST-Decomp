/* HSTMATCH module=EBOOT.BIN start=0x001ee224 end=0x001ee234 symbol=FUN_001ee224 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer to the prize screen of the shared header; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

struct Unk_001ee224 {
    char pad00[0xa0];
    PrizeScreen *prize;       /* 0xa0 */
};

extern struct Unk_001ee224 *DAT_003386b0;
extern void FUN_001ef2e0(PrizeScreen *self);

void FUN_001ee224(void)
{
  FUN_001ef2e0(DAT_003386b0->prize);
}
