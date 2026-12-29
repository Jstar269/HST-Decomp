/* HSTMATCH module=hstp_trans_main.prx start=0x0005f988 end=0x0005fa04 symbol=FUN_0005f988 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the MotionModel of hst/model.h with its floats and its table, and the callees get their address; exact match verified; names and types await human review. */
#include "hst/model.h"

extern void FUN_00060020(unsigned **bits, unsigned count);
extern void FUN_0006037c(int **values, unsigned count);

#define INITIAL_CAPACITY 0x40

void FUN_0005f988(MotionModel *self)
{
  self->unka0 = -1;
  self->motion = 0;
  self->loop = 0;
  self->unkc4 = 1.0f;
  self->frame = 0.0f;
  self->time = 0.0f;
  self->unkd0 = 0;
  if (self->capacity < INITIAL_CAPACITY) {
    FUN_0006037c(&self->values, INITIAL_CAPACITY);
  }
  if ((self->bitWords << 5) < INITIAL_CAPACITY) {
    FUN_00060020(&self->bits, INITIAL_CAPACITY);
  }
}
