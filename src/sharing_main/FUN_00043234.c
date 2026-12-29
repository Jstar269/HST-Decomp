/* HSTMATCH module=hstp_trans_main.prx start=0x00043234 end=0x00043240 symbol=FUN_00043234 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00043234 {
    char pad0[0x68];
    u32 unk68;
};
void FUN_00043234(struct Unk_00043234 *param_1,u32 *param_2)
{
  param_1->unk68 = *param_2;
}
