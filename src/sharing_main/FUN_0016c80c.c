/* HSTMATCH module=hstp_trans_main.prx start=0x0016c80c end=0x0016c814 symbol=FUN_0016c80c lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x23): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0016c80c {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0016c80c(struct Unk_0016c80c *param_1)
{
  return param_1->unk8;
}
