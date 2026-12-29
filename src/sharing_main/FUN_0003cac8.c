/* HSTMATCH module=hstp_trans_main.prx start=0x0003cac8 end=0x0003cad0 symbol=FUN_0003cac8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0003cac8 {
    char pad0[0x824];
    u32 unk824;
};
u32 FUN_0003cac8(struct Unk_0003cac8 *param_1)
{
  return param_1->unk824;
}
