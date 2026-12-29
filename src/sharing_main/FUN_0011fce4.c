/* HSTMATCH module=hstp_trans_main.prx start=0x0011fce4 end=0x0011fcec symbol=FUN_0011fce4 lang=c99 */
/* Clone of src/eboot/FUN_00114fd4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0011fce4 {
    char pad0[0xd0];
    u32 unkd0;
};
void FUN_0011fce4(struct Unk_0011fce4 *param_1,u32 param_2)
{
  param_1->unkd0 = param_2;
}
