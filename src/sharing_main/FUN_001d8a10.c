/* HSTMATCH module=hstp_trans_main.prx start=0x001d8a10 end=0x001d8a18 symbol=FUN_001d8a10 lang=c99 */
/* Clone of src/eboot/FUN_001ca4a0.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d8a10 {
    char pad0[0x98];
    u32 unk98;
};
void FUN_001d8a10(struct Unk_001d8a10 *param_1)
{
  param_1->unk98 = 0;
}
