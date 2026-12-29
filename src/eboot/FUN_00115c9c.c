/* HSTMATCH module=EBOOT.BIN start=0x00115c9c end=0x00115ca4 symbol=FUN_00115c9c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00115c9c {
    char pad0[0x144];
    u8 unk144;
};
void FUN_00115c9c(struct Unk_00115c9c *param_1,u8 param_2)
{
  param_1->unk144 = param_2;
}
