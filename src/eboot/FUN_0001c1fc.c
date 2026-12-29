/* HSTMATCH module=EBOOT.BIN start=0x0001c1fc end=0x0001c204 symbol=FUN_0001c1fc lang=c99 */
/* Clone of src/eboot/FUN_00102e14.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0001c1fc {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_0001c1fc(struct Unk_0001c1fc *param_1)
{
  return param_1->unk14;
}
