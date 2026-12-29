/* HSTMATCH module=hstp_trans_main.prx start=0x001bd0d8 end=0x001bd0e4 symbol=FUN_001bd0d8 lang=c99 */
/* Clone of src/eboot/FUN_001af8d8.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001bac6c();

struct Unk_001bd0d8 {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001bd0d8(struct Unk_001bd0d8 *param_1)
{
  FUN_001bac6c(param_1->unkc,1);
}
