/* HSTMATCH module=hstp_trans_main.prx start=0x00108720 end=0x00108728 symbol=FUN_00108720 lang=c99 */
/* Clone of src/eboot/FUN_00102e1c.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00108720 {
    char pad0[0x20];
    u32 unk20;
};
u32 FUN_00108720(struct Unk_00108720 *param_1)
{
  return param_1->unk20;
}
