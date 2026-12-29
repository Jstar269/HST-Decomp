/* HSTMATCH module=EBOOT.BIN start=0x0012c9c0 end=0x0012c9c8 symbol=FUN_0012c9c0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0012c9c0 {
    char pad0[0x410];
    u8 unk410;
};
u8 FUN_0012c9c0(struct Unk_0012c9c0 *param_1)
{
  return param_1->unk410;
}
