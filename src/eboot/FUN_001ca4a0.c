/* HSTMATCH module=EBOOT.BIN start=0x001ca4a0 end=0x001ca4a8 symbol=FUN_001ca4a0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001ca4a0 {
    char pad0[0x98];
    u32 unk98;
};
void FUN_001ca4a0(struct Unk_001ca4a0 *param_1)
{
  param_1->unk98 = 0;
}
