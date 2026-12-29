/* HSTMATCH module=EBOOT.BIN start=0x001cde28 end=0x001cde30 symbol=FUN_001cde28 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001cde28 {
    char pad0[0x54];
    u8 unk54;
};
u8 FUN_001cde28(struct Unk_001cde28 *param_1)
{
  return param_1->unk54;
}
