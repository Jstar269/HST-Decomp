/* HSTMATCH module=EBOOT.BIN start=0x00054fb0 end=0x00055034 symbol=FUN_00054fb0 lang=c99 */
/* Clone of src/sharing_main/reset_transform_00055ad0.c (hstclone.py tag u3r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types, without casts; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: prototyped float callee signatures for proper EABI float argument passing; exact match verified; names and types await human review. */
#include "hst/model.h"

extern const Float4x4 DAT_002bc410; /* identity */
extern void FUN_00055044(Model *self, const Float4x4 *matrix);
extern void FUN_000550ec(Model *self, float percent);
extern void FUN_000341d8(float *status);
extern void FUN_00055034(Model *self, float x, float y, float z);

/* Start values of a model: no resource, identity matrix and full size. */
void FUN_00054fb0(Model *self)
{
  self->unk90 = 0;
  self->resource = 0;
  FUN_00055044(self, &DAT_002bc410);
  FUN_000550ec(self, 1.0f);
  self->rate = 0.0f;
  self->unk94 = 1.0f;
  FUN_000341d8(self->status);
  self->unk20 = 0.0f;
  self->unk28 = 0.0f;
  self->unk24 = 0.0f;
  self->unk2c = 0.5f;
  FUN_00055034(self, -1.0f, 0.0f, 0.0f);
}
