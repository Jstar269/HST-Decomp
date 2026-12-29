/* HSTMATCH module=hstp_trans_main.prx start=0x00066ecc end=0x00066ed4 symbol=FUN_00066ecc lang=c99 */
/* Clone of src/eboot/FUN_002af0cc.cpp (hstclone.py tag x2): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00066ecc {
    char pad0[0x4];
    u32 unk4;
};
u32 FUN_00066ecc(struct Unk_00066ecc *param_1)
{
  return param_1->unk4;
}
