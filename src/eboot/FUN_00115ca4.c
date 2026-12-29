/* HSTMATCH module=EBOOT.BIN start=0x00115ca4 end=0x00115cac symbol=FUN_00115ca4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00115ca4 {
    char pad0[0x145];
    u8 unk145;
};
void FUN_00115ca4(struct Unk_00115ca4 *param_1,u8 param_2)
{
  param_1->unk145 = param_2;
}
