/* HSTMATCH module=EBOOT.BIN start=0x000c85f0 end=0x000c8708 symbol=FUN_000c85f0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the camera, the ball and the 3D system come from their shared headers, without casts; exact match verified; names and types await human review.
   Projects the live node's vector (sub+0x10) through two basis calls, then writes a scale into the target's
   field at 0xc0: the flat value when the projected w is non-positive, otherwise the base scale times
   kMax / x when x is inside the range. */
#include "hst/ball.h"
#include "hst/model_system.h"
#include "hst/view_camera.h"

struct Marker {
  char pad00[0xc0];
  float scale;                  /* 0xc0 */
};

struct MarkerOwner {
  char pad000[0x48];
  Marker *marker;               /* 0x48 */
  char pad04c[0x2f0 - 0x4c];
  float size;                   /* 0x2f0 */
};

struct Unk_000c85f0 {
  char pad00[0x88];
  Ball *ball;                   /* 0x88 */
};

extern "C" {
extern ModelSystem DAT_00311170;
extern ViewCamera *DAT_003313c4;
extern Unk_000c85f0 *DAT_003386b0;
extern float DAT_002d279c;
extern float DAT_002d27a0;
void FUN_00050824(ModelSystem *self, ViewCamera *camera);
void FUN_00022548(Float4 *dst, const Float4x4 *matrix, const Float4 *v);
}

/* Scales the marker by how far the ball is from the camera: its full size behind the camera, and above the limit on
   the screen no more than the limit. */
extern "C" void FUN_000c85f0(MarkerOwner *self)
{
  Float4 v;

  if (self->marker == 0)
    return;
  ViewCamera *camera = DAT_003313c4;
  Ball *ball = DAT_003386b0->ball;
  FUN_00050824(&DAT_00311170, camera);
  float scale = self->size * DAT_002d279c;
  v.x = ball->pos.x;
  v.y = ball->pos.y;
  v.z = ball->pos.z;
  v.w = ball->pos.w;
  FUN_00022548(&v, &camera->matrixA, &v);
  v.x = scale;
  FUN_00022548(&v, &DAT_00311170.view, &v);
  if (v.w <= 0.0f) {
    self->marker->scale = self->size * DAT_002d279c;
  } else {
    if (v.x <= DAT_002d27a0)
      scale = scale * (DAT_002d27a0 / v.x);
    self->marker->scale = scale;
  }
}
