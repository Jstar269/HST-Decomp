/* HSTMATCH module=EBOOT.BIN start=0x001f293c end=0x001f2944 symbol=FUN_001f293c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00216c28();

struct Unk_001f293c {
    char pad0[0x560];
    u32 unk560;
};
void FUN_001f293c(struct Unk_001f293c *param_1)
{
  FUN_00216c28(param_1->unk560);
}
