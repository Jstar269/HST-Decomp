/* HSTMATCH module=EBOOT.BIN start=0x001da160 end=0x001da168 symbol=FUN_001da160 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001da160 {
    char pad0[0x55];
    u8 unk55;
};
u8 FUN_001da160(struct Unk_001da160 *param_1)
{
  return param_1->unk55;
}
