/* HSTMATCH module=EBOOT.BIN start=0x0021dd0c end=0x0021dd14 symbol=FUN_0021dd0c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0021dd0c {
    char pad0[0x1e5];
    u8 unk1e5;
};
u8 FUN_0021dd0c(struct Unk_0021dd0c *param_1)
{
  return param_1->unk1e5;
}
