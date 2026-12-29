/* HSTMATCH module=EBOOT.BIN start=0x00190250 end=0x00190258 symbol=FUN_00190250 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00190250 {
    char pad0[0x28];
    u32 unk28;
};
void FUN_00190250(struct Unk_00190250 *param_1,u32 param_2)
{
  param_1->unk28 = param_2;
}
