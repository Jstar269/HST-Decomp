/* HSTMATCH module=EBOOT.BIN start=0x0019d268 end=0x0019d270 symbol=FUN_0019d268 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0019d268 {
    char pad0[0x40];
    u32 unk40;
};
u32 FUN_0019d268(struct Unk_0019d268 *param_1)
{
  return param_1->unk40;
}
