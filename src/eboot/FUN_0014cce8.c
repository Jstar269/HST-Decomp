/* HSTMATCH module=EBOOT.BIN start=0x0014cce8 end=0x0014ccf0 symbol=FUN_0014cce8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0014cce8 {
    char pad0[0x4];
    u8 unk4;
};
u8 FUN_0014cce8(struct Unk_0014cce8 *param_1)
{
  return param_1->unk4;
}
