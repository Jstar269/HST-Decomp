/* HSTMATCH module=hstp_trans_main.prx start=0x00277c80 end=0x00277c88 symbol=FUN_00277c80 lang=c99 */
/* Clone of src/eboot/FUN_00266d04.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00277c80 {
    char pad0[0x1f8];
    u32 unk1f8;
};
void FUN_00277c80(struct Unk_00277c80 *param_1,u32 param_2)
{
  param_1->unk1f8 = param_2;
}
