/* HSTMATCH module=hstp_trans_main.prx start=0x001fd6d4 end=0x001fd6dc symbol=FUN_001fd6d4 lang=c99 */
/* Clone of src/eboot/FUN_001ef2d8.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001fd6d4 {
    char pad0[0x524];
    u32 unk524;
};
u32 FUN_001fd6d4(struct Unk_001fd6d4 *param_1)
{
  return param_1->unk524;
}
