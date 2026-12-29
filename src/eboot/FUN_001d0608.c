/* HSTMATCH module=EBOOT.BIN start=0x001d0608 end=0x001d0610 symbol=FUN_001d0608 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_001d0608 {
    char pad0[0x6];
    u16 unk6;
};
u16 FUN_001d0608(struct Unk_001d0608 *param_1)
{
  return param_1->unk6;
}
