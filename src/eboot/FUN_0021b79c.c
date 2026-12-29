/* HSTMATCH module=EBOOT.BIN start=0x0021b79c end=0x0021b7d4 symbol=FUN_0021b79c lang=c99 */
/* Clone of src/eboot/FUN_0021ca68.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/cell_sprite.h"

extern void FUN_00103628();

void FUN_0021b79c(CellSprite *self)
{
  FUN_00103628(self,1);
  self->hidden = 1;
  self->unk64 = -1;
}
