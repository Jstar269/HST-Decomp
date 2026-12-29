/* HSTMATCH module=hstp_trans_main.prx start=0x001e8244 end=0x001e824c symbol=FUN_001e8244 lang=c99 */
/* Clone of src/eboot/FUN_001da160.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e8244 {
    char pad0[0x55];
    u8 unk55;
};
u8 FUN_001e8244(struct Unk_001e8244 *param_1)
{
  return param_1->unk55;
}
