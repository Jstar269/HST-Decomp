/* HSTMATCH module=EBOOT.BIN start=0x000659c8 end=0x000659d0 symbol=FUN_000659c8 lang=c99 */
/* Clone of src/eboot/FUN_002af0cc.cpp (hstclone.py tag c1): addresses substituted; the object is another one, so the text differs from that source; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000659c8 {
    char pad0[0x4];
    u32 unk4;
};
u32 FUN_000659c8(struct Unk_000659c8 *param_1)
{
  return param_1->unk4;
}
