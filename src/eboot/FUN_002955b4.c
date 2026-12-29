/* HSTMATCH module=EBOOT.BIN start=0x002955b4 end=0x002955c8 symbol=FUN_002955b4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_0010b8cc();

struct Unk_002955b4 {
    char pad0[0x58];
    u32 *unk58;
};
void FUN_002955b4(struct Unk_002955b4 *param_1)
{
  FUN_0010b8cc(*param_1->unk58,0,0);
}
