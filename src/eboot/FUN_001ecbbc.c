/* HSTMATCH module=EBOOT.BIN start=0x001ecbbc end=0x001ecbc4 symbol=FUN_001ecbbc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001ecbbc {
    char pad0[0x8];
    u32 unk8;
};
void FUN_001ecbbc(struct Unk_001ecbbc *param_1,u32 param_2)
{
  param_1->unk8 = param_2;
}
