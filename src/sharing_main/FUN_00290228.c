/* HSTMATCH module=hstp_trans_main.prx start=0x00290228 end=0x00290230 symbol=FUN_00290228 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00290228 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_00290228(struct Unk_00290228 *param_1)
{
  return param_1->unk8;
}
