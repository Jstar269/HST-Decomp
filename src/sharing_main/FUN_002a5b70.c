/* HSTMATCH module=hstp_trans_main.prx start=0x002a5b70 end=0x002a5b84 symbol=FUN_002a5b70 lang=c99 */
/* Clone of src/eboot/FUN_002955b4.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00111aa4();

struct Unk_002a5b70 {
    char pad0[0x58];
    u32 *unk58;
};
void FUN_002a5b70(struct Unk_002a5b70 *param_1)
{
  FUN_00111aa4(*param_1->unk58,0,0);
}
