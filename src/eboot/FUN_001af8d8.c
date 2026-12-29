/* HSTMATCH module=EBOOT.BIN start=0x001af8d8 end=0x001af8e4 symbol=FUN_001af8d8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001acc30();

struct Unk_001af8d8 {
    char pad0[0xc];
    u32 unkc;
};
void FUN_001af8d8(struct Unk_001af8d8 *param_1)
{
  FUN_001acc30(param_1->unkc,1);
}
