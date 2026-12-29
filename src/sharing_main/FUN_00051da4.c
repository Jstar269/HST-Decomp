/* HSTMATCH module=hstp_trans_main.prx start=0x00051da4 end=0x00051df0 symbol=FUN_00051da4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003ba4b0;
extern u32 FUN_00050aec();

struct Unk_00051da4 {
    char pad0[0x92];
    u8 unk92;
    u8 unk93;
};
struct Unk_00051da4_b {
    char pad0[0x4];
    u32 unk4;
};
void FUN_00051da4(struct Unk_00051da4_b *param_1,u8 param_2,u8 param_3)
{
  struct Unk_00051da4 *iVar1;
  
  iVar1 = (struct Unk_00051da4 *)(FUN_00050aec((int)&DAT_003ba4b0,param_1->unk4));
  if (iVar1 != 0) {
    iVar1->unk92 = param_2;
    iVar1->unk93 = param_3;
  }
}
