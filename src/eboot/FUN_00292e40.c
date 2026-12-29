/* HSTMATCH module=EBOOT.BIN start=0x00292e40 end=0x00292e48 symbol=FUN_00292e40 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00292e40 {
    char pad0[0x34];
    u32 unk34;
};
void FUN_00292e40(struct Unk_00292e40 *param_1,u32 param_2)
{
  param_1->unk34 = param_2;
}
