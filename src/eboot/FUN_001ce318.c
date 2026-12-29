/* HSTMATCH module=EBOOT.BIN start=0x001ce318 end=0x001ce320 symbol=FUN_001ce318 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001ce318 {
    char pad0[0xec];
    u8 unkec;
};
u8 FUN_001ce318(struct Unk_001ce318 *param_1)
{
  return param_1->unkec;
}
