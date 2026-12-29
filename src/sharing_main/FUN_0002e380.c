/* HSTMATCH module=hstp_trans_main.prx start=0x0002e380 end=0x0002e388 symbol=FUN_0002e380 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002e380 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002e380(struct Unk_0002e380 *param_1)
{
  return param_1->unk8;
}
