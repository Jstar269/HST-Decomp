/* HSTMATCH module=EBOOT.BIN start=0x001ee210 end=0x001ee224 symbol=FUN_001ee210 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer to the prize screen of the shared header; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

struct Unk_001ee210 {
    char pad00[0xa0];
    PrizeScreen *prize;       /* 0xa0 */
};

extern struct Unk_001ee210 *DAT_003386b0;

char *FUN_001ee210(void)
{
  return DAT_003386b0->prize->unk54;
}
