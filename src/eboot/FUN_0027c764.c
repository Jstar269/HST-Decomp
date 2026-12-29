/* HSTMATCH module=EBOOT.BIN start=0x0027c764 end=0x0027c76c symbol=FUN_0027c764 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0027c764 {
    char pad0[0x40];
    u32 unk40;
};
u32 FUN_0027c764(struct Unk_0027c764 *param_1)
{
  return param_1->unk40;
}
