/* HSTMATCH module=EBOOT.BIN start=0x0024747c end=0x0024759c symbol=FUN_0024747c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): copy transform rows and assign position components; corrected by an AI agent (Claude Code, claude-opus-5-6): copy the matrix in an inline function; exact match verified; names and types await human review. */
#include "hst/actor_state.h"
extern void FUN_0024759c(TransformState *self, int on);
extern void FUN_00055044(void *dst, void *src);

/* Copies the four rows of a matrix. */
static inline void CopyMatrix(Float4 *dst, const Float4 *src)
{
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

void FUN_0024747c(TransformState *self)
{
  FUN_0024759c(self, 1);
  self->unk464 = 1;
  self->position.x = self->initial.x;
  self->position.y = self->initial.y;
  self->position.z = self->initial.z;
  self->position.w = self->initial.w;
  self->unk460 = 0;
  CopyMatrix(self->matrix, self->source);
  self->matrix[3].x = self->position.x;
  self->matrix[3].y = self->position.y;
  self->matrix[3].z = self->position.z;
  self->matrix[3].w = self->position.w;
  FUN_00055044(self->copy, self->matrix);
  FUN_00055044(self->unk444, self->matrix);
  self->unk465 = 1;
  self->unk4e0 = 0;
  self->unk4e8 = 0;
  self->unk4bc = 0;
}
