/* HSTMATCH module=hstp_trans_main.prx start=0x001dbab4 end=0x001dbac0 symbol=FUN_001dbab4 lang=c99 */
/* Clone of src/eboot/FUN_001cd3d8.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001dbab4 {
    char pad0[0xf7];
    u8 unkf7;
};
void FUN_001dbab4(struct Unk_001dbab4 *param_1)
{
  param_1->unkf7 = 1;
}
