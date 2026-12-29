/* HSTMATCH module=EBOOT.BIN start=0x0021b400 end=0x0021b42c symbol=FUN_0021b400 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00103628();

struct Unk_0021b400 {
    char pad0[0x54];
    u8 unk54;
};
/* Clears the finished flag after calling FUN_00103628 with 0. */
void FUN_0021b400(struct Unk_0021b400 *self)
{
  FUN_00103628((int)self,0);
  self->unk54 = 0;
}
