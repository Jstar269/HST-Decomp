/* HSTMATCH module=hstp_trans_main.prx start=0x001e40e8 end=0x001e40f4 symbol=FUN_001e40e8 lang=c99 */
/* Clone of src/eboot/FUN_001d62f8.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001e40e8 {
    char pad0[0x20];
    u32 unk20;
};
void FUN_001e40e8(struct Unk_001e40e8 *param_1,u32 *param_2)
{
  *param_2 = param_1->unk20;
}
