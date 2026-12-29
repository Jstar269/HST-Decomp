/* HSTMATCH module=EBOOT.BIN start=0x002667f4 end=0x002667fc symbol=FUN_002667f4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002667f4 {
    char pad0[0x114];
    u8 unk114;
};
void FUN_002667f4(struct Unk_002667f4 *param_1,u8 param_2)
{
  param_1->unk114 = param_2;
}
