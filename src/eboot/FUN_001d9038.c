/* HSTMATCH module=EBOOT.BIN start=0x001d9038 end=0x001d9048 symbol=FUN_001d9038 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d9038 {
    char pad0[0x4];
    int unk4;
};
bool FUN_001d9038(struct Unk_001d9038 *param_1)
{
  return param_1->unk4 == 1;
}
