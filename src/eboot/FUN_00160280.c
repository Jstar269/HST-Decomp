/* HSTMATCH module=EBOOT.BIN start=0x00160280 end=0x00160288 symbol=FUN_00160280 lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00160280 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_00160280(struct Unk_00160280 *param_1)
{
  return param_1->unk8;
}
