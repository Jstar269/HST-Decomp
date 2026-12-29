/* HSTMATCH module=hstp_trans_main.prx start=0x001e0fc4 end=0x001e0fcc symbol=FUN_001e0fc4 lang=c99 */
/* Clone of src/eboot/FUN_001d31c0.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e0fc4 {
    char pad0[0x84];
    u32 unk84;
};
void FUN_001e0fc4(struct Unk_001e0fc4 *param_1,u32 param_2)
{
  param_1->unk84 = param_2;
}
