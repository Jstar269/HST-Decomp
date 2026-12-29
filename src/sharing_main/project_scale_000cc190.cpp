/* HSTMATCH module=hstp_trans_main.prx start=0x000cc190 end=0x000cc2a8 symbol=FUN_000cc190 lang=c++ */
/* Clone of src/eboot/project_scale_000c85f0.cpp (hstclone.py tag c015707): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the camera, the ball and the 3D system come from their shared headers, without casts; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review.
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

struct Unk_000cc190 {
  char pad00[0x88];
  Ball *ball;                   /* 0x88 */
};

extern "C" {
extern ModelSystem DAT_003ba4b0;
extern ViewCamera *DAT_003da704;
extern Unk_000cc190 *DAT_003e19f0;
extern float DAT_00378884;
extern float DAT_00378888;
void FUN_00051138(ModelSystem *self, ViewCamera *camera);
void FUN_00022570(Float4 *dst, const Float4x4 *matrix, const Float4 *v);
}

/* Scales the marker by how far the ball is from the camera: its full size behind the camera, and above the limit on
   the screen no more than the limit. */
extern "C" void FUN_000cc190(MarkerOwner *self)
{
  Float4 v;

  if (self->marker == 0)
    return;
  ViewCamera *camera = DAT_003da704;
  Ball *ball = DAT_003e19f0->ball;
  FUN_00051138(&DAT_003ba4b0, camera);
  float scale = self->size * DAT_00378884;
  v.x = ball->pos.x;
  v.y = ball->pos.y;
  v.z = ball->pos.z;
  v.w = ball->pos.w;
  FUN_00022570(&v, &camera->matrixA, &v);
  v.x = scale;
  FUN_00022570(&v, &DAT_003ba4b0.view, &v);
  if (v.w <= 0.0f) {
    self->marker->scale = self->size * DAT_00378884;
  } else {
    if (v.x <= DAT_00378888)
      scale = scale * (DAT_00378888 / v.x);
    self->marker->scale = scale;
  }
}
