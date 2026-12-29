/* HSTMATCH module=hstp_trans_main.prx start=0x00064ad8 end=0x00064bcc symbol=FUN_00064ad8 lang=c99 */
/* Clone of src/eboot/setup_transform_00063c14.c (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the first call takes the object, as in the other setup functions; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/ramp_obj.h"
extern int FUN_000648d0(RampObj *);
extern void FUN_00064418(RampVec4 *, RampObj *);
extern RampVec4 FUN_0004c898(const RampVec4 *);
extern void FUN_00051d40(void *, int);

/* Sets up the ramp with a transformed start value, an end value of (1,1,1,0) and the given duration. */
void FUN_00064ad8(RampObj *self, int frames, float value)
{
  RampVec4 transformed;
  RampVec4 identity;
  RampVec4 input;
  RampVec4 *source;
  identity.x = 1.0f;
  identity.y = 1.0f;
  identity.z = 1.0f;
  identity.w = 1.0f;
  if (FUN_000648d0(self) != 0) {
    source = &identity;
  } else {
    FUN_00064418(&input, self);
    source = &input;
  }
  transformed = FUN_0004c898(source);
  self->from.x = transformed.x;
  self->from.y = transformed.y;
  self->from.z = transformed.z;
  self->from.w = transformed.w;
  self->to.x = 1.0f;
  self->to.y = 1.0f;
  self->to.z = 1.0f;
  self->to.w = 0.0f;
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
  self->unk53 = 1;
  self->unk54 = value;
}
