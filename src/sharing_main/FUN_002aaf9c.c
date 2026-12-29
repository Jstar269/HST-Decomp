/* HSTMATCH module=hstp_trans_main.prx start=0x002aaf9c end=0x002aafa4 symbol=FUN_002aaf9c lang=c99 */
/* Clone of src/eboot/FUN_0029bd04.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002aaf9c {
    char pad0[0x28];
    u32 unk28;
};
u32 FUN_002aaf9c(struct Unk_002aaf9c *param_1)
{
  return param_1->unk28;
}
