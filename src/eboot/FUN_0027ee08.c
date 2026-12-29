/* HSTMATCH module=EBOOT.BIN start=0x0027ee08 end=0x0027ee10 symbol=FUN_0027ee08 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0027ee08 {
    char pad0[0x14];
    u32 unk14;
};
u32 FUN_0027ee08(struct Unk_0027ee08 *param_1)
{
  return param_1->unk14;
}
