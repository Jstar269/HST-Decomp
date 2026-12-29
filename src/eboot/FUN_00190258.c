/* HSTMATCH module=EBOOT.BIN start=0x00190258 end=0x00190260 symbol=FUN_00190258 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00190258 {
    char pad0[0x24];
    u32 unk24;
};
void FUN_00190258(struct Unk_00190258 *param_1,u32 param_2)
{
  param_1->unk24 = param_2;
}
