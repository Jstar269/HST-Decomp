/* HSTMATCH module=EBOOT.BIN start=0x00065a78 end=0x00065a80 symbol=FUN_00065a78 lang=c99 */
/* Clone of src/eboot/FUN_002af0cc.cpp (hstclone.py tag c1): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00065a78 {
    char pad0[0x4];
    u32 unk4;
};
u32 FUN_00065a78(struct Unk_00065a78 *param_1)
{
  return param_1->unk4;
}
