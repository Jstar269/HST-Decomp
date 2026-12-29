/* HSTMATCH module=hstp_trans_main.prx start=0x001aa704 end=0x001aa710 symbol=FUN_001aa704 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001aa704 {
    char pad0[0x40];
    u32 unk40;
};
void FUN_001aa704(struct Unk_001aa704 *param_1)
{
  param_1->unk40 = 1;
}
