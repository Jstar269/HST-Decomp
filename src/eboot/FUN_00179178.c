/* HSTMATCH module=EBOOT.BIN start=0x00179178 end=0x00179190 symbol=FUN_00179178 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00179178 {
    char pad0[0x1d4];
    int *unk1d4;
};
u32 FUN_00179178(struct Unk_00179178 *param_1,int param_2)
{
  return *(u32 *)(*param_1->unk1d4 + param_2 * 4);
}
