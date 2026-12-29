/* HSTMATCH module=hstp_trans_main.prx start=0x0004a110 end=0x0004a118 symbol=FUN_0004a110 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0004a110 {
    char pad0[0x164];
    u32 unk164;
};
u32 FUN_0004a110(struct Unk_0004a110 *param_1)
{
  return param_1->unk164;
}
