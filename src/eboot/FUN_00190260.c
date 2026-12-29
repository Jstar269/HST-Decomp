/* HSTMATCH module=EBOOT.BIN start=0x00190260 end=0x00190268 symbol=FUN_00190260 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00190260 {
    char pad0[0x1c];
    u32 unk1c;
};
void FUN_00190260(struct Unk_00190260 *param_1,u32 param_2)
{
  param_1->unk1c = param_2;
}
