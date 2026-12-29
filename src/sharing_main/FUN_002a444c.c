/* HSTMATCH module=hstp_trans_main.prx start=0x002a444c end=0x002a4454 symbol=FUN_002a444c lang=c99 */
/* Clone of src/eboot/FUN_00292e40.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002a444c {
    char pad0[0x34];
    u32 unk34;
};
void FUN_002a444c(struct Unk_002a444c *param_1,u32 param_2)
{
  param_1->unk34 = param_2;
}
