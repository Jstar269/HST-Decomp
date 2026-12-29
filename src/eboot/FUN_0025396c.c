/* HSTMATCH module=EBOOT.BIN start=0x0025396c end=0x00253974 symbol=FUN_0025396c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0025396c {
    char pad0[0x18];
    u32 unk18;
};
u32 FUN_0025396c(struct Unk_0025396c *param_1)
{
  return param_1->unk18;
}
