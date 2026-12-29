/* HSTMATCH module=hstp_trans_main.prx start=0x0022ad10 end=0x0022ad48 symbol=FUN_0022ad10 lang=c99 */
/* Clone of src/eboot/FUN_0021ca68.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/cell_sprite.h"

extern void FUN_00108f54();

void FUN_0022ad10(CellSprite *self)
{
  FUN_00108f54(self,1);
  self->hidden = 1;
  self->unk64 = -1;
}
