/* HSTMATCH module=EBOOT.BIN start=0x001d1ec4 end=0x001d1ecc symbol=FUN_001d1ec4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d1ec4 {
    char pad0[0x1c0];
    u32 unk1c0;
};
u32 FUN_001d1ec4(struct Unk_001d1ec4 *param_1)
{
  return param_1->unk1c0;
}
