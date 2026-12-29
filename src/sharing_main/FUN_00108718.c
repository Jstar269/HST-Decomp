/* HSTMATCH module=hstp_trans_main.prx start=0x00108718 end=0x00108720 symbol=FUN_00108718 lang=c99 */
/* Clone of src/eboot/FUN_00102e14.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00108718 {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_00108718(struct Unk_00108718 *param_1)
{
  return param_1->unk14;
}
