/* HSTMATCH module=EBOOT.BIN start=0x00023b9c end=0x00023bb8 symbol=FUN_00023b9c lang=c99 */
/* Clone of src/sharing_main/FUN_00023bc4.c (hstclone.py tag c20r): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00023b9c {
    char pad0[0x64];
    u32 unk64;
    u32 unk68;
    u32 unk6c;
};
void FUN_00023b9c(struct Unk_00023b9c *param_1,u32 param_2,u32 param_3,u32 param_4)
{
  if (param_1 != 0) {
    param_1->unk6c = param_4;
    param_1->unk64 = param_2;
    param_1->unk68 = param_3;
  }
}
