/* HSTMATCH module=hstp_trans_main.prx start=0x002c6fac end=0x002c6fb4 symbol=FUN_002c6fac lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002c6fac {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_002c6fac(struct Unk_002c6fac *param_1)
{
  return param_1->unk8;
}
