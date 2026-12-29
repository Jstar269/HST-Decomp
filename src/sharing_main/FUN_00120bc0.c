/* HSTMATCH module=hstp_trans_main.prx start=0x00120bc0 end=0x00120bc8 symbol=FUN_00120bc0 lang=c99 */
/* Clone of src/eboot/FUN_00115ca4.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00120bc0 {
    char pad0[0x145];
    u8 unk145;
};
void FUN_00120bc0(struct Unk_00120bc0 *param_1,u8 param_2)
{
  param_1->unk145 = param_2;
}
