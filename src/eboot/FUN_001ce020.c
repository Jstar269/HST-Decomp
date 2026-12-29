/* HSTMATCH module=EBOOT.BIN start=0x001ce020 end=0x001ce028 symbol=FUN_001ce020 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001ce020 {
    char pad0[0x34];
    u32 unk34;
};
u32 FUN_001ce020(struct Unk_001ce020 *param_1)
{
  return param_1->unk34;
}
