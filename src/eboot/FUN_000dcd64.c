/* HSTMATCH module=EBOOT.BIN start=0x000dcd64 end=0x000dcd6c symbol=FUN_000dcd64 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_000dcd64 {
    char pad0[0xac];
    u32 unkac;
};
void FUN_000dcd64(struct Unk_000dcd64 *param_1,u32 param_2)
{
  param_1->unkac = param_2;
}
