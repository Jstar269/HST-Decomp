/* HSTMATCH module=EBOOT.BIN start=0x001d62f8 end=0x001d6304 symbol=FUN_001d62f8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d62f8 {
    char pad0[0x20];
    u32 unk20;
};
void FUN_001d62f8(struct Unk_001d62f8 *param_1,u32 *param_2)
{
  *param_2 = param_1->unk20;
}
