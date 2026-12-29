/* HSTMATCH module=EBOOT.BIN start=0x001af9f4 end=0x001afa00 symbol=FUN_001af9f4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001ad350();

struct Unk_001af9f4 {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001af9f4(struct Unk_001af9f4 *param_1)
{
  FUN_001ad350(param_1->unkc,1);
}
