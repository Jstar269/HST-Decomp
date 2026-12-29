/* HSTMATCH module=EBOOT.BIN start=0x00114fd4 end=0x00114fdc symbol=FUN_00114fd4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00114fd4 {
    char pad0[0xd0];
    u32 unkd0;
};
void FUN_00114fd4(struct Unk_00114fd4 *param_1,u32 param_2)
{
  param_1->unkd0 = param_2;
}
