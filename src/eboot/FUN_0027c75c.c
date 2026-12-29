/* HSTMATCH module=EBOOT.BIN start=0x0027c75c end=0x0027c764 symbol=FUN_0027c75c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0027c75c {
    char pad0[0x3c];
    u32 unk3c;
};
u32 FUN_0027c75c(struct Unk_0027c75c *param_1)
{
  return param_1->unk3c;
}
