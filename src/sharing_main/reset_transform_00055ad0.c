/* HSTMATCH module=hstp_trans_main.prx start=0x00055ad0 end=0x00055b54 symbol=FUN_00055ad0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: prototyped float callee signatures for proper EABI float argument passing; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types, without casts; exact match verified; names and types await human review. */
#include "hst/model.h"

extern const Float4x4 DAT_002cc260; /* identity */
extern void FUN_00055b64(Model *self, const Float4x4 *matrix);
extern void FUN_00055c0c(Model *self, float percent);
extern void FUN_00034200(float *status);
extern void FUN_00055b54(Model *self, float x, float y, float z);

/* Start values of a model: no resource, identity matrix and full size. */
void FUN_00055ad0(Model *self)
{
  self->unk90 = 0;
  self->resource = 0;
  FUN_00055b64(self, &DAT_002cc260);
  FUN_00055c0c(self, 1.0f);
  self->rate = 0.0f;
  self->unk94 = 1.0f;
  FUN_00034200(self->status);
  self->unk20 = 0.0f;
  self->unk28 = 0.0f;
  self->unk24 = 0.0f;
  self->unk2c = 0.5f;
  FUN_00055b54(self, -1.0f, 0.0f, 0.0f);
}
