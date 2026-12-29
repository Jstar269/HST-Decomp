/* HSTMATCH module=hstp_trans_main.prx start=0x0019ca70 end=0x0019ca78 symbol=FUN_0019ca70 lang=c99 */
/* Clone of src/eboot/FUN_00190260.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0019ca70 {
    char pad0[0x1c];
    u32 unk1c;
};
void FUN_0019ca70(struct Unk_0019ca70 *param_1,u32 param_2)
{
  param_1->unk1c = param_2;
}
