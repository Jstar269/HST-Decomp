/* HSTMATCH module=EBOOT.BIN start=0x0010a674 end=0x0010a684 symbol=FUN_0010a674 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0010a674 {
    char pad0[0x240];
    int unk240;
};
bool FUN_0010a674(struct Unk_0010a674 *param_1)
{
  return param_1->unk240 == 1;
}
