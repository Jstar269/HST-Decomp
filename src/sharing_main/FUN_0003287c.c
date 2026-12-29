/* HSTMATCH module=hstp_trans_main.prx start=0x0003287c end=0x00032888 symbol=FUN_0003287c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern int FUN_00032770();

struct Unk_0003287c {
    char pad0[0x4];
    u32 unk4;
    char pad8[0x10];
    char unk18[0x4];
};
void FUN_0003287c(struct Unk_0003287c *param_1)
{
  FUN_00032770((int)param_1,param_1->unk4,((int)param_1->unk18));
}
