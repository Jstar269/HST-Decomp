/* HSTMATCH module=EBOOT.BIN start=0x00190248 end=0x00190250 symbol=FUN_00190248 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00190248 {
    char pad0[0x30];
    u32 unk30;
};
void FUN_00190248(struct Unk_00190248 *param_1,u32 param_2)
{
  param_1->unk30 = param_2;
}
