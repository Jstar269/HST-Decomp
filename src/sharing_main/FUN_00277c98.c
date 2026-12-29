/* HSTMATCH module=hstp_trans_main.prx start=0x00277c98 end=0x00277ca0 symbol=FUN_00277c98 lang=c99 */
/* Clone of src/eboot/FUN_00266d1c.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00277c98 {
    char pad0[0x120];
    u8 unk120;
};
u8 FUN_00277c98(struct Unk_00277c98 *param_1)
{
  return param_1->unk120;
}
