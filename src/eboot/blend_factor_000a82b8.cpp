/* HSTMATCH module=EBOOT.BIN start=0x000a82b8 end=0x000a8494 symbol=FUN_000a82b8 lang=c++ */
/* Clone of src/sharing_main/blend_factor_000aacac.cpp (hstclone.py tag c17b203): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read swing level and lateral reach from the player and character record; exact match verified; names and types await human review. */

#define Vec4Add FUN_00022418
#define Vec4Sub FUN_00022434
#define Vec4Mul FUN_00022450
#include "hst/player_ai.h"

struct CharaRecord {
    char pad0[0x2c];
    float reachSide;  /* 0x2c, centimetres */
};

extern "C" {
extern float DAT_002d46ac;
extern char DAT_00341120[];
extern int DAT_00341284;
extern int DAT_00341288;
extern float DAT_00341294;
extern float DAT_0034129c;
extern CharaRecord *FUN_000b3c68(PlayerAI *);
extern float FUN_001621c0(char *, int);
extern float FUN_0016442c(CharaRecord *, int);
extern float FUN_00164474(CharaRecord *, int);
extern float fabsf(float);
}

static inline float Min(const float &a, const float &b)
{
  return !(a > b) ? a : b;
}

extern "C" float FUN_000a82b8(float offset, PlayerAI *player)
{
  float w2;
  float w1;
  float v = offset - DAT_0034129c * 0.01f;
  float res = 0.0f;
  float av = fabsf(v);
  if (av > FUN_001621c0(DAT_00341120, 0) * 0.01f) {
    int sign;
    if (v < 0.0f) {
      sign = -1;
    } else {
      sign = 1;
    }
    float w = v - (float)sign * (FUN_001621c0(DAT_00341120, 0) * 0.01f);
    float q;
    if (w > 0.0f) {
      q = w / (DAT_00341294 * 0.01f * (float)DAT_00341284);
    } else {
      q = w / (DAT_00341294 * 0.01f * (float)DAT_00341288);
    }
    res = Min(q, DAT_002d46ac);
  }
  w1 = FUN_00164474(FUN_000b3c68(player), player->swingLevel) * 0.01f;
  w2 = FUN_0016442c(FUN_000b3c68(player), player->swingLevel) * 0.01f;
  return (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b3c68(player)->reachSide * 0.01f);
}
