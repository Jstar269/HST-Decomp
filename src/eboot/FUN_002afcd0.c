/* HSTMATCH module=EBOOT.BIN start=0x002afcd0 end=0x002afce0 symbol=FUN_002afcd0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_002afcd0 {
    char pad0[0x168];
    u8 unk168;
};
extern struct Unk_002afcd0 *DAT_0034b5d8;

u8 FUN_002afcd0(void)
{
  return DAT_0034b5d8->unk168;
}
