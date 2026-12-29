/* HSTMATCH module=hstp_trans_main.prx start=0x0005cfa0 end=0x0005cffc symbol=FUN_0005cfa0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ViewCamera of hst/view_camera.h; exact match verified; names and types await human review. */
#include "hst/view_camera.h"

extern float FUN_0000b8c0(float x);     /* atanf */
extern float FUN_0000c018(float x);     /* tanf */

/* Field of view in the other direction, in degrees. */
float FUN_0005cfa0(ViewCamera *self)
{
  float t;

  t = FUN_0000c018(self->fovDeg * 0.008726646f);
  t = FUN_0000b8c0(t * (self->unk224 / self->unk220));
  return t * 114.59156f;
}
