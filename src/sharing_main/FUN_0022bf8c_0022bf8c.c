/* HSTMATCH module=hstp_trans_main.prx start=0x0022bf8c end=0x0022bfdc symbol=FUN_0022bf8c lang=c99 */
/* Clone of src/eboot/FUN_0021ca18_0021ca18.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: typed the integer count and float-one fields; readability pass; exact match verified; names and types await human review. */
#include "hst/cell_sprite.h"

extern void FUN_00108dac();

/* Copies the position into both state objects and sets their unk78 to 1.0f. */
void FUN_0022bf8c(CellSprite *self)
{
  self->unk64 = 100;
  self->state[0]->x = self->x;
  self->state[0]->y = self->y;
  self->state[0]->unk78 = 1.0f;
  self->state[1]->x = self->x;
  self->state[1]->y = self->y;
  self->state[1]->unk78 = 1.0f;
  FUN_00108dac(self);
  return;
}
