/* HSTMATCH module=hstp_trans_main.prx start=0x0001ef14 end=0x0001ef24 symbol=FUN_0001ef14 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0001ef14 {
    char pad0[0x24];
    u8 unk24;
    char pad25[0x7];
    u8 unk2c;
    char pad2d[0x7];
    u8 unk34;
};
void FUN_0001ef14(struct Unk_0001ef14 *param_1,u8 param_2)
{
  param_1->unk24 = param_2;
  param_1->unk2c = param_2;
  param_1->unk34 = param_2;
}
