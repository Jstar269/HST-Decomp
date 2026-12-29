/* HSTMATCH module=EBOOT.BIN start=0x00031b40 end=0x00031b48 symbol=FUN_00031b40 lang=c99 */
/* Clone of src/eboot/FUN_001d0608.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00031b40 {
    char pad0[0x6];
    u16 unk6;
};
u16 FUN_00031b40(struct Unk_00031b40 *param_1)
{
  return param_1->unk6;
}
