/* HSTMATCH module=EBOOT.BIN start=0x000abc64 end=0x000abdcc symbol=FUN_000abc64 lang=c99 */
/* Clone of src/sharing_main/vec4_setup_000ae658.c (hstclone.py tag s10170049c1r1e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use typed player coordinates and the scene ball; exact match verified; names and types await human review. */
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
extern float DAT_002d46b8;
extern float DAT_002d46bc;
extern float DAT_002d46c0;
extern Scene *DAT_003386b0;
extern void FUN_00022450(Float4 *param_1, Float4 *param_2, Float4 *param_3);
extern void FUN_000adb10(Obj *param_1, float *param_2, float *param_3, int param_4);

void FUN_000abc64(float *param_1, Obj *param_2, int param_3, float *param_4,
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
  FUN_000adb10(param_2, param_4, param_5, param_3);
  float k = 2.0574f;
  v.x = *param_4 * (1.3716f * DAT_002d46b8) + k * fVar1;
  v.y = -DAT_003386b0->ball->unk110;
  float a = DAT_002d46bc * 6.4007998f;
  float b = DAT_002d46c0 * 6.4007998f;
  v.z = *param_5 * (0.5f * (b - a)) + 0.5f * (a + b);
  v.w = 1.0f;
  FUN_00022450(&v, &v, &param_2->unk5a0);
  param_1[0] = v.x;
  param_1[1] = v.y;
  param_1[2] = v.z;
  param_1[3] = v.w;
}
