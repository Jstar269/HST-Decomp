/* HSTMATCH module=EBOOT.BIN start=0x001d9048 end=0x001d9050 symbol=FUN_001d9048 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d9048 {
    char pad0[0xbbc];
    u8 unkbbc;
};
u8 FUN_001d9048(struct Unk_001d9048 *param_1)
{
  return param_1->unkbbc;
}
