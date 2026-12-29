/* HSTMATCH module=EBOOT.BIN start=0x000fb868 end=0x000fb874 symbol=FUN_000fb868 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_001fc4e8();

struct Unk_000fb868 {
    char pad0[0x40];
    u32 unk40;
};
void FUN_000fb868(struct Unk_000fb868 *param_1)
{
  FUN_001fc4e8(param_1->unk40,0);
}
