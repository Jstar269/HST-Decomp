/* HSTMATCH module=EBOOT.BIN start=0x001ef2d8 end=0x001ef2e0 symbol=FUN_001ef2d8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001ef2d8 {
    char pad0[0x524];
    u32 unk524;
};
u32 FUN_001ef2d8(struct Unk_001ef2d8 *param_1)
{
  return param_1->unk524;
}
