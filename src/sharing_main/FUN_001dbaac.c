/* HSTMATCH module=hstp_trans_main.prx start=0x001dbaac end=0x001dbab4 symbol=FUN_001dbaac lang=c99 */
/* Clone of src/eboot/FUN_001cd3d0.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dbaac {
    char pad0[0xf7];
    u8 unkf7;
};
void FUN_001dbaac(struct Unk_001dbaac *param_1)
{
  param_1->unkf7 = 0;
}
