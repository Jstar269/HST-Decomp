/* HSTMATCH module=EBOOT.BIN start=0x0002f0ec end=0x0002f0f4 symbol=FUN_0002f0ec lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002f0ec {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002f0ec(struct Unk_0002f0ec *param_1)
{
  return param_1->unk8;
}
