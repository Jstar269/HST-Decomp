/* HSTMATCH module=hstp_trans_main.prx start=0x0001bb2c end=0x0001bb38 symbol=FUN_0001bb2c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0001bb2c {
    char pad0[0x18];
    u32 unk18;
    u32 unk1c;
};
void FUN_0001bb2c(struct Unk_0001bb2c *param_1,u32 param_2,u32 param_3)
{
  param_1->unk18 = param_2;
  param_1->unk1c = param_3;
}
