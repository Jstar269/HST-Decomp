/* HSTMATCH module=hstp_trans_main.prx start=0x000ae658 end=0x000ae7c0 symbol=FUN_000ae658 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): use typed player coordinates and the scene ball; exact match verified; names and types await human review. */
#include "hst/scene.h"
#include "hst/ball.h"
#include "hst/vec.h"

struct Obj {
  char pad00[0x140];
  int unk140;
  char pad144[0x580 - 0x144];
  Float4 position;
  char pad590[0x10];
  Float4 unk5a0;
};
extern float DAT_0037acc0;
extern float DAT_0037acc4;
extern float DAT_0037acc8;
extern Scene *DAT_003e19f0;
extern void FUN_00022478(Float4 *param_1, Float4 *param_2, Float4 *param_3);
extern void FUN_000b07f0(Obj *param_1, float *param_2, float *param_3, int param_4);

void FUN_000ae658(float *param_1, Obj *param_2, int param_3, float *param_4,
                  float *param_5)
{
  float fVar1;
  Float4 v;
  if (param_2->position.x > 0.0f) {
    fVar1 = -1.0f;
  }
  else {
    fVar1 = 1.0f;
  }
  *param_4 = 0.0f;
  *param_5 = 0.0f;
  if (param_3 == 0) {
    param_3 = param_2->unk140;
  }
  FUN_000b07f0(param_2, param_4, param_5, param_3);
  float k = 2.0574f;
  v.x = *param_4 * (1.3716f * DAT_0037acc0) + k * fVar1;
  v.y = -DAT_003e19f0->ball->unk110;
  float a = DAT_0037acc4 * 6.4007998f;
  float b = DAT_0037acc8 * 6.4007998f;
  v.z = *param_5 * (0.5f * (b - a)) + 0.5f * (a + b);
  v.w = 1.0f;
  FUN_00022478(&v, &v, &param_2->unk5a0);
  param_1[0] = v.x;
  param_1[1] = v.y;
  param_1[2] = v.z;
  param_1[3] = v.w;
}
