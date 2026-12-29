/* HSTMATCH module=hstp_trans_main.prx start=0x0028dad4 end=0x0028dadc symbol=FUN_0028dad4 lang=c99 */
/* Clone of src/eboot/FUN_00125220.c (hstclone.py tag u4r3s): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0028dad4 {
    char pad0[0x40];
    u32 unk40;
};
u32 FUN_0028dad4(struct Unk_0028dad4 *param_1)
{
  return param_1->unk40;
}
