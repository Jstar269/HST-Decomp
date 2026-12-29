/* HSTMATCH module=EBOOT.BIN start=0x0005c318 end=0x0005c374 symbol=FUN_0005c318 lang=c99 */
/* Clone of src/sharing_main/FUN_0005cfa0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the ViewCamera of hst/view_camera.h; exact match verified; names and types await human review. */
#include "hst/view_camera.h"

extern float FUN_0000b8a8(float x);     /* atanf */
extern float FUN_0000c000(float x);     /* tanf */

/* Field of view in the other direction, in degrees. */
float FUN_0005c318(ViewCamera *self)
{
  float t;

  t = FUN_0000c000(self->fovDeg * 0.008726646f);
  t = FUN_0000b8a8(t * (self->unk224 / self->unk220));
  return t * 114.59156f;
}
