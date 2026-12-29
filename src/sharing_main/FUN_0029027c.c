/* HSTMATCH module=hstp_trans_main.prx start=0x0029027c end=0x00290284 symbol=FUN_0029027c lang=c99 */
/* Clone of src/eboot/FUN_00102e14.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0029027c {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_0029027c(struct Unk_0029027c *param_1)
{
  return param_1->unk14;
}
