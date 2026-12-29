/* HSTMATCH module=EBOOT.BIN start=0x001f294c end=0x001f2954 symbol=FUN_001f294c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00216c28();

struct Unk_001f294c {
    char pad0[0x560];
    u32 unk560;
};
void FUN_001f294c(struct Unk_001f294c *param_1)
{
  FUN_00216c28(param_1->unk560);
}
