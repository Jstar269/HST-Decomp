/* HSTMATCH module=EBOOT.BIN start=0x00051404 end=0x00051450 symbol=FUN_00051404 lang=c99 */
/* Clone of src/sharing_main/FUN_00051da4.c (hstclone.py tag c20r): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_00311170;
extern u32 FUN_00050210();

struct Unk_00051404 {
    char pad0[0x92];
    u8 unk92;
    u8 unk93;
};
struct Unk_00051404_b {
    char pad0[0x4];
    u32 unk4;
};
void FUN_00051404(struct Unk_00051404_b *param_1,u8 param_2,u8 param_3)
{
  struct Unk_00051404 *iVar1;
  
  iVar1 = (struct Unk_00051404 *)(FUN_00050210((int)&DAT_00311170,param_1->unk4));
  if (iVar1 != 0) {
    iVar1->unk92 = param_2;
    iVar1->unk93 = param_3;
  }
}
