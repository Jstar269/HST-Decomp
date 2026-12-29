/* HSTMATCH module=hstp_trans_main.prx start=0x0019ca60 end=0x0019ca68 symbol=FUN_0019ca60 lang=c99 */
/* Clone of src/eboot/FUN_00190250.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0019ca60 {
    char pad0[0x28];
    u32 unk28;
};
void FUN_0019ca60(struct Unk_0019ca60 *param_1,u32 param_2)
{
  param_1->unk28 = param_2;
}
