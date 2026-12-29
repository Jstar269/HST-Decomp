/* HSTMATCH module=hstp_trans_main.prx start=0x00263dec end=0x00263df4 symbol=FUN_00263dec lang=c99 */
/* Clone of src/eboot/FUN_0025396c.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00263dec {
    char pad0[0x18];
    u32 unk18;
};
u32 FUN_00263dec(struct Unk_00263dec *param_1)
{
  return param_1->unk18;
}
