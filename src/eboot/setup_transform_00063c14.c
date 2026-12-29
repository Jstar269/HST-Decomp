/* HSTMATCH module=EBOOT.BIN start=0x00063c14 end=0x00063d08 symbol=FUN_00063c14 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the first call takes the object, as in the other setup functions; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/ramp_obj.h"
extern int FUN_00063a0c(RampObj *);
extern void FUN_00063554(RampVec4 *, RampObj *);
extern RampVec4 FUN_0004c644(const RampVec4 *);
extern void FUN_000513a0(void *, int);

/* Sets up the ramp with a transformed start value, an end value of (1,1,1,0) and the given duration. */
void FUN_00063c14(RampObj *self, int frames, float value)
{
  RampVec4 transformed;
  RampVec4 identity;
  RampVec4 input;
  RampVec4 *source;
  identity.x = 1.0f;
  identity.y = 1.0f;
  identity.z = 1.0f;
  identity.w = 1.0f;
  if (FUN_00063a0c(self) != 0) {
    source = &identity;
  } else {
    FUN_00063554(&input, self);
    source = &input;
  }
  transformed = FUN_0004c644(source);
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
  FUN_000513a0(self->handle, 0);
  self->unk40 = 0;
  self->unk41 = 0;
  self->limit = RAMP_DEFAULT_LIMIT;
  self->unk50 = 0;
  self->unk51 = 0;
  self->unk52 = 1;
  self->unk53 = 1;
  self->unk54 = value;
}
