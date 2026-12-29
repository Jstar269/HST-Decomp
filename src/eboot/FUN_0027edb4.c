/* HSTMATCH module=EBOOT.BIN start=0x0027edb4 end=0x0027edbc symbol=FUN_0027edb4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0027edb4 {
    char pad0[0x8];
    u32 unk8;
};
u32 FUN_0027edb4(struct Unk_0027edb4 *param_1)
{
  return param_1->unk8;
}
