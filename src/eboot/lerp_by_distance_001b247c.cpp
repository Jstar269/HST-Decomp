/* HSTMATCH module=EBOOT.BIN start=0x001b247c end=0x001b25bc symbol=FUN_001b247c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the shared camera position and vector type; exact match verified; names and types await human review. */
#include "hst/quad_buffer.h"

extern "C" {
extern float DAT_002e9918;
extern float DAT_002e991c;
extern float DAT_002e9920;
float sqrtf(float);
}

static inline const float &Max(const float &a, const float &b)
{
  return a < b ? b : a;
}

static inline float Clamp(const float &value, const float &lo, const float &hi)
{
  return value < lo ? lo : (!(value > hi) ? value : hi);
}

/* Linear blend between two values by the horizontal distance to `ref`: `near_value` at or inside
   `near_dist`, `far_value` at `far_dist` and beyond (the blend factor is clamped to a global range). */
extern "C" float FUN_001b247c(void *self, const Vec4 *ref, const Vec4 *pos, float far_value, float near_value, float near_dist, float far_dist)
{
  pos = pos ? pos : &g_pCamera->position;
  Vec4 d = *pos;
  Vec4 r;
  Vec4Sub(&r, &d, ref);
  float len = sqrtf(r.x * r.x + r.z * r.z);
  float range = far_dist - near_dist;
  float t = 1.0f - (len - near_dist) / Max(range, DAT_002e9918);
  float c = Clamp(t, DAT_002e991c, DAT_002e9920);
  return far_value + c * (near_value - far_value);
}
