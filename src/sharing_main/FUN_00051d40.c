/* HSTMATCH module=hstp_trans_main.prx start=0x00051d40 end=0x00051d84 symbol=FUN_00051d40 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: expressed the three stores as ascending switch cases; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_00051d40 {
    char pad0[0x1c];
    u32 unk1c;
};
void FUN_00051d40(struct Unk_00051d40 *param_1,int param_2)
{
  switch (param_2) {
    case 0: param_1->unk1c = 0x10; break;
    case 1: param_1->unk1c = 0x11; break;
    case 2: param_1->unk1c = 0x12; break;
  }
}
