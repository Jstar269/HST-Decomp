/* HSTMATCH module=hstp_trans_main.prx start=0x001587d0 end=0x001587d8 symbol=FUN_001587d0 lang=c99 */
/* Clone of src/eboot/FUN_0014cce8.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001587d0 {
    char pad0[0x4];
    u8 unk4;
};
u8 FUN_001587d0(struct Unk_001587d0 *param_1)
{
  return param_1->unk4;
}
