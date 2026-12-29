/* HSTMATCH module=hstp_trans_main.prx start=0x00200d48 end=0x00200d50 symbol=FUN_00200d48 lang=c99 */
/* Clone of src/eboot/FUN_001f293c.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00225c2c();

struct Unk_00200d48 {
    char pad0[0x560];
    u32 unk560;
};
void FUN_00200d48(struct Unk_00200d48 *param_1)
{
  FUN_00225c2c(param_1->unk560);
}
