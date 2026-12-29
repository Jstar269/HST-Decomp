/* HSTMATCH module=hstp_trans_main.prx start=0x001c0510 end=0x001c0650 symbol=FUN_001c0510 lang=c++ */
/* Clone of src/eboot/lerp_by_distance_001b247c.cpp (hstclone.py tag c21sn4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the shared camera position and vector type; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/quad_buffer.h"

extern "C" {
extern float DAT_00391430;
extern float DAT_00391434;
extern float DAT_00391438;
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

extern "C" float FUN_001c0510(void *self, const Vec4 *ref, const Vec4 *pos, float a, float b, float lo, float hi)
{
  pos = pos ? pos : &g_pCamera->position;
  Vec4 d = *pos;
  Vec4 r;
  Vec4Sub(&r, &d, ref);
  float len = sqrtf(r.x * r.x + r.z * r.z);
  float range = hi - lo;
  float t = 1.0f - (len - lo) / Max(range, DAT_00391430);
  float c = Clamp(t, DAT_00391434, DAT_00391438);
  return a + c * (b - a);
}
