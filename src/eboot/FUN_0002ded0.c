/* HSTMATCH module=EBOOT.BIN start=0x0002ded0 end=0x0002ded8 symbol=FUN_0002ded0 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002ded0 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002ded0(struct Unk_0002ded0 *param_1)
{
  return param_1->unk8;
}
