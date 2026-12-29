/* HSTMATCH module=hstp_trans_main.prx start=0x0002f114 end=0x0002f11c symbol=FUN_0002f114 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002f114 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002f114(struct Unk_0002f114 *param_1)
{
  return param_1->unk8;
}
