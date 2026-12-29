/* HSTMATCH module=EBOOT.BIN start=0x001e8424 end=0x001e84c8 symbol=FUN_001e8424 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed animators of the result scene; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_002177d4(Animator *, int, int, int, int, int);

/* Starts the slide of three boxes. */
void FUN_001e8424(ResultScene *self)
{
  FUN_002177d4(&self->anim279c, self->anim279c.x + 350, self->anim279c.y,
               self->anim279c.x, self->anim279c.y, 5);
  FUN_002177d4(&self->anim48, self->anim48.cx, self->anim48.cy,
               (int)((float)self->anim48.cx + -140.0f), self->anim48.cy, 5);
  FUN_002177d4(&self->anim168, self->anim168.x, self->anim168.y,
               (int)((float)self->anim168.x + -140.0f), self->anim168.y, 5);
}
