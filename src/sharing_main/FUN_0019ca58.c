/* HSTMATCH module=hstp_trans_main.prx start=0x0019ca58 end=0x0019ca60 symbol=FUN_0019ca58 lang=c99 */
/* Clone of src/eboot/FUN_00190248.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0019ca58 {
    char pad0[0x30];
    u32 unk30;
};
void FUN_0019ca58(struct Unk_0019ca58 *param_1,u32 param_2)
{
  param_1->unk30 = param_2;
}
