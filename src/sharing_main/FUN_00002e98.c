/* HSTMATCH module=hstp_trans_main.prx start=0x00002e98 end=0x00002ea0 symbol=FUN_00002e98 lang=c99 */
/* Clone of src/eboot/FUN_002af0cc.cpp (hstclone.py tag x2): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00002e98 {
    char pad0[0x4];
    u32 unk4;
};
u32 FUN_00002e98(struct Unk_00002e98 *param_1)
{
  return param_1->unk4;
}
