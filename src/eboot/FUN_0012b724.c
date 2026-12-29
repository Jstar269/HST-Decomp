/* HSTMATCH module=EBOOT.BIN start=0x0012b724 end=0x0012b72c symbol=FUN_0012b724 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0012b724 {
    char pad0[0x404];
    u8 unk404;
};
void FUN_0012b724(struct Unk_0012b724 *param_1,u8 param_2)
{
  param_1->unk404 = param_2;
}
