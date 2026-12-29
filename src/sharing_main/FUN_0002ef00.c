/* HSTMATCH module=hstp_trans_main.prx start=0x0002ef00 end=0x0002ef08 symbol=FUN_0002ef00 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002ef00 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002ef00(struct Unk_0002ef00 *param_1)
{
  return param_1->unk8;
}
