/* HSTMATCH module=hstp_trans_main.prx start=0x00136b90 end=0x00136b98 symbol=FUN_00136b90 lang=c99 */
/* Clone of src/eboot/FUN_0012b724.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00136b90 {
    char pad0[0x404];
    u8 unk404;
};
void FUN_00136b90(struct Unk_00136b90 *param_1,u8 param_2)
{
  param_1->unk404 = param_2;
}
