/* HSTMATCH module=hstp_trans_main.prx start=0x002776fc end=0x00277704 symbol=FUN_002776fc lang=c99 */
/* Clone of src/eboot/FUN_002667f4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002776fc {
    char pad0[0x114];
    u8 unk114;
};
void FUN_002776fc(struct Unk_002776fc *param_1,u8 param_2)
{
  param_1->unk114 = param_2;
}
