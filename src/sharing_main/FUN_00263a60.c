/* HSTMATCH module=hstp_trans_main.prx start=0x00263a60 end=0x00263a68 symbol=FUN_00263a60 lang=c99 */
/* Clone of src/eboot/FUN_00253628.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00263a60 {
    char pad0[0x38];
    u32 unk38;
};
u32 FUN_00263a60(struct Unk_00263a60 *param_1)
{
  return param_1->unk38;
}
