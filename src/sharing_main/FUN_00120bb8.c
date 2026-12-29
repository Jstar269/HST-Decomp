/* HSTMATCH module=hstp_trans_main.prx start=0x00120bb8 end=0x00120bc0 symbol=FUN_00120bb8 lang=c99 */
/* Clone of src/eboot/FUN_00115c9c.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00120bb8 {
    char pad0[0x144];
    u8 unk144;
};
void FUN_00120bb8(struct Unk_00120bb8 *param_1,u8 param_2)
{
  param_1->unk144 = param_2;
}
