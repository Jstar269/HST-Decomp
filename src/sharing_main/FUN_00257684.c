/* HSTMATCH module=hstp_trans_main.prx start=0x00257684 end=0x002577a4 symbol=FUN_00257684 lang=c99 */
/* Clone of src/eboot/FUN_0024747c.c (hstclone.py tag c015707): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): copy transform rows and assign position components; corrected by an AI agent (Claude Code, claude-opus-5-6): copy the matrix in an inline function; exact match verified; names and types await human review. */
#include "hst/actor_state.h"
extern void FUN_002577a4(TransformState *self, int on);
extern void FUN_00055b64(void *dst, void *src);

/* Copies the four rows of a matrix. */
static inline void CopyMatrix(Float4 *dst, const Float4 *src)
{
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

void FUN_00257684(TransformState *self)
{
  FUN_002577a4(self, 1);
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
  FUN_00055b64(self->copy, self->matrix);
  FUN_00055b64(self->unk444, self->matrix);
  self->unk465 = 1;
  self->unk4e0 = 0;
  self->unk4e8 = 0;
  self->unk4bc = 0;
}
