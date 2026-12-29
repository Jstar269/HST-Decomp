/* HSTMATCH module=hstp_trans_main.prx start=0x0002f06c end=0x0002f074 symbol=FUN_0002f06c lang=c99 */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag x2): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0002f06c {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0002f06c(struct Unk_0002f06c *param_1)
{
  return param_1->unk8;
}
