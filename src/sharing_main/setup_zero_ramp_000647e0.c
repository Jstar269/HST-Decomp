/* HSTMATCH module=hstp_trans_main.prx start=0x000647e0 end=0x000648d0 symbol=FUN_000647e0 lang=c99 */
/* Clone of src/eboot/setup_zero_ramp_0006391c.c (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Continued the setup_transform reconstruction using the shared ramp layout. */
#include "hst/ramp_obj.h"

extern int FUN_000648d0(RampObj *);
extern void FUN_00064418(RampVec4 *, RampObj *);
extern void FUN_0004c898(RampVec4 *, const RampVec4 *);
extern void FUN_00051d40(void *, int);

/* Start at the current blend, or zero if the previous ramp has finished.
   The target is the zero vector with its fourth component set to one. */
void FUN_000647e0(RampObj *self, int frames, float value)
{
  RampVec4 start;
  RampVec4 zero;
  RampVec4 input;
  const RampVec4 *source;

  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  zero.w = 0.0f;
  if (FUN_000648d0(self) != 0) {
    source = &zero;
  } else {
    FUN_00064418(&input, self);
    source = &input;
  }

  FUN_0004c898(&start, source);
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

  FUN_00051d40(self->handle, 0);
  self->unk40 = 0;
  self->unk41 = 0;
  self->limit = RAMP_DEFAULT_LIMIT;
  self->unk50 = 0;
  self->unk51 = 0;
  self->unk52 = 1;
  self->unk53 = 0;
  self->unk54 = value;
}

