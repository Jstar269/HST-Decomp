/* HSTMATCH module=EBOOT.BIN start=0x001d31c0 end=0x001d31c8 symbol=FUN_001d31c0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d31c0 {
    char pad0[0x84];
    u32 unk84;
};
void FUN_001d31c0(struct Unk_001d31c0 *param_1,u32 param_2)
{
  param_1->unk84 = param_2;
}
