/* HSTMATCH module=EBOOT.BIN start=0x0017df44 end=0x0017df4c symbol=FUN_0017df44 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0017df44 {
    char pad0[0x41];
    u8 unk41;
};
void FUN_0017df44(struct Unk_0017df44 *param_1)
{
  param_1->unk41 = 0;
}
