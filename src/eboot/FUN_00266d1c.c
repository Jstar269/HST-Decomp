/* HSTMATCH module=EBOOT.BIN start=0x00266d1c end=0x00266d24 symbol=FUN_00266d1c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00266d1c {
    char pad0[0x120];
    u8 unk120;
};
u8 FUN_00266d1c(struct Unk_00266d1c *param_1)
{
  return param_1->unk120;
}
