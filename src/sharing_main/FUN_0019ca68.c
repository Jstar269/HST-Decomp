/* HSTMATCH module=hstp_trans_main.prx start=0x0019ca68 end=0x0019ca70 symbol=FUN_0019ca68 lang=c99 */
/* Clone of src/eboot/FUN_00190258.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0019ca68 {
    char pad0[0x24];
    u32 unk24;
};
void FUN_0019ca68(struct Unk_0019ca68 *param_1,u32 param_2)
{
  param_1->unk24 = param_2;
}
