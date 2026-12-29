/* HSTMATCH module=EBOOT.BIN start=0x0001f1fc end=0x0001f20c symbol=FUN_0001f1fc lang=c99 */
/* Clone of src/sharing_main/FUN_0001ef14.c (hstclone.py tag c20r): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0001f1fc {
    char pad0[0x24];
    u8 unk24;
    char pad25[0x7];
    u8 unk2c;
    char pad2d[0x7];
    u8 unk34;
};
void FUN_0001f1fc(struct Unk_0001f1fc *param_1,u8 param_2)
{
  param_1->unk24 = param_2;
  param_1->unk2c = param_2;
  param_1->unk34 = param_2;
}
