/* HSTMATCH module=EBOOT.BIN start=0x001cd3d0 end=0x001cd3d8 symbol=FUN_001cd3d0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001cd3d0 {
    char pad0[0xf7];
    u8 unkf7;
};
void FUN_001cd3d0(struct Unk_001cd3d0 *param_1)
{
  param_1->unkf7 = 0;
}
