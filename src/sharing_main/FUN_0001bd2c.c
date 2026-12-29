/* HSTMATCH module=hstp_trans_main.prx start=0x0001bd2c end=0x0001bd34 symbol=FUN_0001bd2c lang=c99 */
/* Clone of src/eboot/FUN_00102e14.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0001bd2c {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_0001bd2c(struct Unk_0001bd2c *param_1)
{
  return param_1->unk14;
}
