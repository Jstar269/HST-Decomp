/* HSTMATCH module=EBOOT.BIN start=0x001d57a8 end=0x001d57b0 symbol=FUN_001d57a8 lang=c99 */
/* Clone of src/eboot/FUN_001cde28.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d57a8 {
    char pad0[0x54];
    u8 unk54;
};
u8 FUN_001d57a8(struct Unk_001d57a8 *param_1)
{
  return param_1->unk54;
}
