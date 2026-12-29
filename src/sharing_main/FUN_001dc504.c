/* HSTMATCH module=hstp_trans_main.prx start=0x001dc504 end=0x001dc50c symbol=FUN_001dc504 lang=c99 */
/* Clone of src/eboot/FUN_001cde28.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dc504 {
    char pad0[0x54];
    u8 unk54;
};
u8 FUN_001dc504(struct Unk_001dc504 *param_1)
{
  return param_1->unk54;
}
