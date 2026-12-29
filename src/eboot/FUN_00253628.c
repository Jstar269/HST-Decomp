/* HSTMATCH module=EBOOT.BIN start=0x00253628 end=0x00253630 symbol=FUN_00253628 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00253628 {
    char pad0[0x38];
    u32 unk38;
};
u32 FUN_00253628(struct Unk_00253628 *param_1)
{
  return param_1->unk38;
}
