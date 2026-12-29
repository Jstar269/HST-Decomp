/* HSTMATCH module=EBOOT.BIN start=0x0017df2c end=0x0017df34 symbol=FUN_0017df2c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0017df2c {
    char pad0[0x58];
    u8 unk58;
};
void FUN_0017df2c(struct Unk_0017df2c *param_1)
{
  param_1->unk58 = 0;
}
