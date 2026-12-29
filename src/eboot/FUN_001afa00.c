/* HSTMATCH module=EBOOT.BIN start=0x001afa00 end=0x001afa0c symbol=FUN_001afa00 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001ad604();

struct Unk_001afa00 {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001afa00(struct Unk_001afa00 *param_1)
{
  FUN_001ad604(param_1->unkc,1);
}
