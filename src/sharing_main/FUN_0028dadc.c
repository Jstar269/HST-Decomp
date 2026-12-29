/* HSTMATCH module=hstp_trans_main.prx start=0x0028dadc end=0x0028dae4 symbol=FUN_0028dadc lang=c99 */
/* Clone of src/eboot/FUN_00125228.c (hstclone.py tag u4r3s): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0028dadc {
    char pad0[0x44];
    u32 unk44;
};
u32 FUN_0028dadc(struct Unk_0028dadc *param_1)
{
  return param_1->unk44;
}
