/* HSTMATCH module=EBOOT.BIN start=0x0006391c end=0x00063a0c symbol=FUN_0006391c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Continued the setup_transform reconstruction using the shared ramp layout. */
#include "hst/ramp_obj.h"

extern int FUN_00063a0c(RampObj *);
extern void FUN_00063554(RampVec4 *, RampObj *);
extern void FUN_0004c644(RampVec4 *, const RampVec4 *);
extern void FUN_000513a0(void *, int);

/* Start at the current blend, or zero if the previous ramp has finished.
   The target is the zero vector with its fourth component set to one. */
void FUN_0006391c(RampObj *self, int frames, float value)
{
  RampVec4 start;
  RampVec4 zero;
  RampVec4 input;
  const RampVec4 *source;

  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  zero.w = 0.0f;
  if (FUN_00063a0c(self) != 0) {
    source = &zero;
  } else {
    FUN_00063554(&input, self);
    source = &input;
  }

  FUN_0004c644(&start, source);
  self->from.x = start.x;
  self->from.y = start.y;
  self->from.z = start.z;
  self->from.w = start.w;
  self->to.x = 0.0f;
  self->to.y = 0.0f;
  self->to.z = 0.0f;
  self->to.w = 1.0f;

  self->duration = (float)frames;
  self->remaining = (float)frames;
  self->unk10 = -1.0f;

  FUN_000513a0(self->handle, 0);
  self->unk40 = 0;
  self->unk41 = 0;
  self->limit = RAMP_DEFAULT_LIMIT;
  self->unk50 = 0;
  self->unk51 = 0;
  self->unk52 = 1;
  self->unk53 = 0;
  self->unk54 = value;
}

