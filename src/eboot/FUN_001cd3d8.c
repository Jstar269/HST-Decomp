/* HSTMATCH module=EBOOT.BIN start=0x001cd3d8 end=0x001cd3e4 symbol=FUN_001cd3d8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001cd3d8 {
    char pad0[0xf7];
    u8 unkf7;
};
void FUN_001cd3d8(struct Unk_001cd3d8 *param_1)
{
  param_1->unkf7 = 1;
}
