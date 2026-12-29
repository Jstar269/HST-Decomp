/* HSTMATCH module=hstp_trans_main.prx start=0x0002e444 end=0x0002e44c symbol=FUN_0002e444 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002e444 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002e444(struct Unk_0002e444 *param_1)
{
  return param_1->unk8;
}
