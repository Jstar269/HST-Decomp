/* HSTMATCH module=EBOOT.BIN start=0x00114fc0 end=0x00114fd4 symbol=FUN_00114fc0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00114fc0 {
    char pad0[0x10];
    int unk10;
};
u32 FUN_00114fc0(struct Unk_00114fc0 *param_1,int param_2)
{
  return *(u32 *)(param_1->unk10 + param_2 * 4);
}
