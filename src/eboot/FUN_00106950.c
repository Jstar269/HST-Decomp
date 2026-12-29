/* HSTMATCH module=EBOOT.BIN start=0x00106950 end=0x00106958 symbol=FUN_00106950 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00106950 {
    char pad0[0xd8];
    u32 unkd8;
};
void FUN_00106950(struct Unk_00106950 *param_1)
{
  param_1->unkd8 = 0;
}
