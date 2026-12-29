/* HSTMATCH module=hstp_trans_main.prx start=0x000f5660 end=0x000f5668 symbol=FUN_000f5660 lang=c99 */
/* Clone of src/eboot/FUN_000eff98.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000f5660 {
    char pad0[0x104];
    u16 unk104;
};
void FUN_000f5660(struct Unk_000f5660 *param_1,u16 param_2)
{
  param_1->unk104 = param_2;
}
