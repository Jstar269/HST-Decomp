/* HSTMATCH module=EBOOT.BIN start=0x000650e0 end=0x000650e8 symbol=FUN_000650e0 lang=c99 */
/* CSV table reader: row count (this+8); see docs/DATA-TABLES.md */
/* Clone of src/eboot/FUN_0027edb4.c (hstclone.py tag c1): addresses substituted; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000650e0 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_000650e0(struct Unk_000650e0 *param_1)
{
  return param_1->unk8;
}
