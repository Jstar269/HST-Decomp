/* HSTMATCH module=EBOOT.BIN start=0x001cd584 end=0x001cd58c symbol=FUN_001cd584 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001cd584 {
    char pad0[0x168];
    u32 unk168;
};
void FUN_001cd584(struct Unk_001cd584 *param_1,u32 param_2)
{
  param_1->unk168 = param_2;
}
