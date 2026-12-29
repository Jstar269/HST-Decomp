/* HSTMATCH module=EBOOT.BIN start=0x001d6200 end=0x001d6208 symbol=FUN_001d6200 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d6200 {
    char pad0[0x24];
    u32 unk24;
};
u32 FUN_001d6200(struct Unk_001d6200 *param_1)
{
  return param_1->unk24;
}
