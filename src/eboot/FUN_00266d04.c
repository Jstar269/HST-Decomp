/* HSTMATCH module=EBOOT.BIN start=0x00266d04 end=0x00266d0c symbol=FUN_00266d04 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00266d04 {
    char pad0[0x1f8];
    u32 unk1f8;
};
void FUN_00266d04(struct Unk_00266d04 *param_1,u32 param_2)
{
  param_1->unk1f8 = param_2;
}
