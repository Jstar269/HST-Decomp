/* HSTMATCH module=EBOOT.BIN start=0x0029bd04 end=0x0029bd0c symbol=FUN_0029bd04 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0029bd04 {
    char pad0[0x28];
    u32 unk28;
};
u32 FUN_0029bd04(struct Unk_0029bd04 *param_1)
{
  return param_1->unk28;
}
