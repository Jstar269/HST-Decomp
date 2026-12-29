/* HSTMATCH module=hstp_trans_main.prx start=0x00023bc4 end=0x00023be0 symbol=FUN_00023bc4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00023bc4 {
    char pad0[0x64];
    u32 unk64;
    u32 unk68;
    u32 unk6c;
};
void FUN_00023bc4(struct Unk_00023bc4 *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  if (param_1 != 0) {
    param_1->unk6c = param_4;
    param_1->unk64 = param_2;
    param_1->unk68 = param_3;
  }
}
