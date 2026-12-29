/* HSTMATCH module=hstp_trans_main.prx start=0x001aa710 end=0x001aa718 symbol=FUN_001aa710 lang=c99 */
/* Clone of src/eboot/FUN_00125220.c (hstclone.py tag x23): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001aa710 {
    char pad0[0x40];
    u32 unk40;
};
u32 FUN_001aa710(struct Unk_001aa710 *param_1)
{
  return param_1->unk40;
}
