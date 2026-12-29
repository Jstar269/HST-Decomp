/* HSTMATCH module=EBOOT.BIN start=0x0005eb98 end=0x0005ec14 symbol=FUN_0005eb98 lang=c99 */
/* Clone of src/sharing_main/FUN_0005f988.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h with its floats and its table, and the callees get their address; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_0005f230(unsigned **bits, unsigned count);
extern void FUN_0005f58c(int **values, unsigned count);

#define INITIAL_CAPACITY 0x40

void FUN_0005eb98(MotionModel *self)
{
  self->unka0 = -1;
  self->motion = 0;
  self->loop = 0;
  self->unkc4 = 1.0f;
  self->frame = 0.0f;
  self->time = 0.0f;
  self->unkd0 = 0;
  if (self->capacity < INITIAL_CAPACITY) {
    FUN_0005f58c(&self->values, INITIAL_CAPACITY);
  }
  if ((self->bitWords << 5) < INITIAL_CAPACITY) {
    FUN_0005f230(&self->bits, INITIAL_CAPACITY);
  }
}
