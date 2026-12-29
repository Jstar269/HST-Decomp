/* HSTMATCH module=hstp_trans_main.prx start=0x001dc9f4 end=0x001dc9fc symbol=FUN_001dc9f4 lang=c99 */
/* Clone of src/eboot/FUN_001ce318.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dc9f4 {
    char pad0[0xec];
    u8 unkec;
};
u8 FUN_001dc9f4(struct Unk_001dc9f4 *param_1)
{
  return param_1->unkec;
}
