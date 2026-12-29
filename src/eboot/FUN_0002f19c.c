/* HSTMATCH module=EBOOT.BIN start=0x0002f19c end=0x0002f1a4 symbol=FUN_0002f19c lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002f19c {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002f19c(struct Unk_0002f19c *param_1)
{
  return param_1->unk8;
}
