/* HSTMATCH module=EBOOT.BIN start=0x002b720c end=0x002b7214 symbol=FUN_002b720c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002b720c {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_002b720c(struct Unk_002b720c *param_1)
{
  return param_1->unk8;
}
