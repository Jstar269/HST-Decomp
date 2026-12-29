/* HSTMATCH module=EBOOT.BIN start=0x002af1ac end=0x002af1bc symbol=FUN_002af1ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002af1ac {
    char pad0[0x1054];
    u32 unk1054;
};
extern struct Unk_002af1ac *DAT_00341ccc;

u32 FUN_002af1ac(void)
{
  return DAT_00341ccc->unk1054;
}
