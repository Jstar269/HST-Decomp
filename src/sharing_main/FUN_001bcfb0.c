/* HSTMATCH module=hstp_trans_main.prx start=0x001bcfb0 end=0x001bcfbc symbol=FUN_001bcfb0 lang=c99 */
/* Clone of src/eboot/FUN_001af8d8.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001ba298();

struct Unk_001bcfb0 {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001bcfb0(struct Unk_001bcfb0 *param_1)
{
  FUN_001ba298(param_1->unkc,1);
}
