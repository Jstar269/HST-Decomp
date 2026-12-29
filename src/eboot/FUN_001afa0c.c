/* HSTMATCH module=EBOOT.BIN start=0x001afa0c end=0x001afa18 symbol=FUN_001afa0c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001ad89c();

struct Unk_001afa0c {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001afa0c(struct Unk_001afa0c *param_1)
{
  FUN_001ad89c(param_1->unkc,1);
}
