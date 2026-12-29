/* HSTMATCH module=EBOOT.BIN start=0x001068bc end=0x001068c4 symbol=FUN_001068bc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001068bc {
    char pad0[0xd0];
    u32 unkd0;
};
void FUN_001068bc(struct Unk_001068bc *param_1)
{
  param_1->unkd0 = 0;
}
