/* HSTMATCH module=EBOOT.BIN start=0x00102e1c end=0x00102e24 symbol=FUN_00102e1c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00102e1c {
    char pad0[0x20];
    u32 unk20;
};
u32 FUN_00102e1c(struct Unk_00102e1c *param_1)
{
  return param_1->unk20;
}
