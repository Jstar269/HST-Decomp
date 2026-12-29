/* HSTMATCH module=hstp_trans_main.prx start=0x00065fa4 end=0x00065fac symbol=FUN_00065fa4 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00065fa4 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_00065fa4(struct Unk_00065fa4 *param_1)
{
  return param_1->unk8;
}
