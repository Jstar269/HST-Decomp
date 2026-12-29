/* HSTMATCH module=hstp_trans_main.prx start=0x000514cc end=0x00051500 symbol=FUN_000514cc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000514cc {
    char pad0[0x1a0b4];
    u8 unk1a0b4;
    u8 unk1a0b5;
    u8 unk1a0b6;
    u8 unk1a0b7;
};
void FUN_000514cc(struct Unk_000514cc *param_1,u8 param_2,u8 param_3,u8 param_4, u8 param_5)
{
  param_1->unk1a0b4 = param_2;
  param_1->unk1a0b5 = param_3;
  param_1->unk1a0b6 = param_4;
  param_1->unk1a0b7 = param_5;
}
