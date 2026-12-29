/* HSTMATCH module=EBOOT.BIN start=0x00102e14 end=0x00102e1c symbol=FUN_00102e14 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00102e14 {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_00102e14(struct Unk_00102e14 *param_1)
{
  return param_1->unk14;
}
