/* HSTMATCH module=hstp_trans_main.prx start=0x00137e2c end=0x00137e34 symbol=FUN_00137e2c lang=c99 */
/* Clone of src/eboot/FUN_0012c9c0.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00137e2c {
    char pad0[0x410];
    u8 unk410;
};
u8 FUN_00137e2c(struct Unk_00137e2c *param_1)
{
  return param_1->unk410;
}
