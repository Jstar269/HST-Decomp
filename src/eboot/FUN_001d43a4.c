/* HSTMATCH module=EBOOT.BIN start=0x001d43a4 end=0x001d43b4 symbol=FUN_001d43a4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d43a4 {
    char pad0[0xe];
    u16 unke;
};
bool FUN_001d43a4(struct Unk_001d43a4 *param_1)
{
  return (param_1->unke & 3) != 0;
}
