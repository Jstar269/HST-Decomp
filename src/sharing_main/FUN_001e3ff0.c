/* HSTMATCH module=hstp_trans_main.prx start=0x001e3ff0 end=0x001e3ff8 symbol=FUN_001e3ff0 lang=c99 */
/* Clone of src/eboot/FUN_001d6200.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e3ff0 {
    char pad0[0x24];
    u32 unk24;
};
u32 FUN_001e3ff0(struct Unk_001e3ff0 *param_1)
{
  return param_1->unk24;
}
