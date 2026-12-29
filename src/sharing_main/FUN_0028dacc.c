/* HSTMATCH module=hstp_trans_main.prx start=0x0028dacc end=0x0028dad4 symbol=FUN_0028dacc lang=c99 */
/* Clone of src/eboot/FUN_00125218.c (hstclone.py tag u4r3s): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0028dacc {
    char pad0[0x3c];
    u32 unk3c;
};
u32 FUN_0028dacc(struct Unk_0028dacc *param_1)
{
  return param_1->unk3c;
}
