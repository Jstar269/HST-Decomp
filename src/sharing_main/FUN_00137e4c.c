/* HSTMATCH module=hstp_trans_main.prx start=0x00137e4c end=0x00137e54 symbol=FUN_00137e4c lang=c99 */
/* Clone of src/eboot/FUN_0012c9e0.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00137e4c {
    char pad0[0x330];
    u32 unk330;
};
void FUN_00137e4c(struct Unk_00137e4c *param_1,u32 param_2)
{
  param_1->unk330 = param_2;
}
