/* HSTMATCH module=hstp_trans_main.prx start=0x001dfcc8 end=0x001dfcd0 symbol=FUN_001dfcc8 lang=c99 */
/* Clone of src/eboot/FUN_001d1ec4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dfcc8 {
    char pad0[0x1c0];
    u32 unk1c0;
};
u32 FUN_001dfcc8(struct Unk_001dfcc8 *param_1)
{
  return param_1->unk1c0;
}
