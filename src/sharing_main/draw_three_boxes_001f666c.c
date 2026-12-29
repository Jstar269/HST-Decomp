/* HSTMATCH module=hstp_trans_main.prx start=0x001f666c end=0x001f6710 symbol=FUN_001f666c lang=c99 */
/* Clone of src/eboot/draw_three_boxes_001e8424.c (hstclone.py tag c21sn35s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed animators of the result scene; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_0022687c(Animator *, int, int, int, int, int);

/* Starts the slide of three boxes. */
void FUN_001f666c(ResultScene *self)
{
  FUN_0022687c(&self->anim279c, self->anim279c.x + 350, self->anim279c.y,
               self->anim279c.x, self->anim279c.y, 5);
  FUN_0022687c(&self->anim48, self->anim48.cx, self->anim48.cy,
               (int)((float)self->anim48.cx + -140.0f), self->anim48.cy, 5);
  FUN_0022687c(&self->anim168, self->anim168.x, self->anim168.y,
               (int)((float)self->anim168.x + -140.0f), self->anim168.y, 5);
}
