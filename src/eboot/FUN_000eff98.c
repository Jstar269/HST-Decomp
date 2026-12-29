/* HSTMATCH module=EBOOT.BIN start=0x000eff98 end=0x000effa0 symbol=FUN_000eff98 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000eff98 {
    char pad0[0x104];
    u16 unk104;
};
void FUN_000eff98(struct Unk_000eff98 *param_1,u16 param_2)
{
  param_1->unk104 = param_2;
}
