/* HSTMATCH module=hstp_trans_main.prx start=0x00049c0c end=0x00049c14 symbol=FUN_00049c0c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00049c0c {
    char pad0[0x164];
    u32 unk164;
};
u32 FUN_00049c0c(struct Unk_00049c0c *param_1)
{
  return param_1->unk164;
}
