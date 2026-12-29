/* HSTMATCH module=EBOOT.BIN start=0x0012c9e0 end=0x0012c9e8 symbol=FUN_0012c9e0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0012c9e0 {
    char pad0[0x330];
    u32 unk330;
};
void FUN_0012c9e0(struct Unk_0012c9e0 *param_1,u32 param_2)
{
  param_1->unk330 = param_2;
}
