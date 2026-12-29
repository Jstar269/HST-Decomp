/* HSTMATCH module=hstp_trans_main.prx start=0x000ada38 end=0x000ade4c symbol=FUN_000ada38 lang=c++ */
/* Clone of src/eboot/blend_band_check_000ab044.cpp (hstclone.py tag clean-pilot-20261227): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use PlayerAI swing level and character reach for the two bands; corrected by an AI agent (Claude Code, claude-opus-5-6): both helpers are plain early returns; the outer band calls the blended test again because it is a test of its own (0xa8de8 is that test out of line); exact match verified; names and types await human review. */
#pragma inline_depth(8)
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#include "hst/player_ai.h"

struct CharaRecord {
    char pad0[0x2c];
    float reachSide;  /* 0x2c, centimetres */
};

extern "C" {
extern float DAT_0037acb4;
extern char DAT_003ea460[];
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern float DAT_003ea5d4;
extern float DAT_003ea5dc;
extern CharaRecord *FUN_000b6e80(PlayerAI *);
extern float FUN_0016e74c(char *, int);
extern float FUN_001709a0(CharaRecord *, int);
extern float FUN_001709e8(CharaRecord *, int);
extern float fabsf(float);
}

static inline float Min(const float &a, const float &b)
{
  return !(a > b) ? a : b;
}

/* True when the ball is within the blended reach: the reach shrinks with the time it is met too early or too late. */
static inline bool Inside(PlayerAI *obj, float *off)
{
  float v;
  float res;
  float av;
  float w2;
  float w1;
  float blend;

  v = off[2] - DAT_003ea5dc * 0.01f;
  res = 0.0f;
  av = fabsf(v);
  if (av > FUN_0016e74c(DAT_003ea460, 0) * 0.01f) {
    int sign;
    float w;
    float q;
    if (v < 0.0f) {
      sign = -1;
    } else {
      sign = 1;
    }
    w = v - (float)sign * (FUN_0016e74c(DAT_003ea460, 0) * 0.01f);
    if (w > 0.0f) {
      q = w / (DAT_003ea5d4 * 0.01f * (float)DAT_003ea5c4);
    } else {
      q = w / (DAT_003ea5d4 * 0.01f * (float)DAT_003ea5c8);
    }
    res = Min(q, DAT_0037acb4);
  }
  w1 = FUN_001709e8(FUN_000b6e80(obj), obj->swingLevel) * 0.01f;
  w2 = FUN_001709a0(FUN_000b6e80(obj), obj->swingLevel) * 0.01f;
  blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b6e80(obj)->reachSide * 0.01f);
  if (fabsf(off[0]) < blend)
    return true;
  return false;
}

/* The test of the function 0xab7dc: within the full reach, but not within the blended one. */
static inline bool InsideOuterBand(PlayerAI *obj, float *off)
{
  if (fabsf(off[0]) < FUN_000b6e80(obj)->reachSide * 0.01f && !Inside(obj, off))
    return true;
  return false;
}

/* True when the offset is inside the blended band, or inside the plain band but not the blended one. */
extern "C" bool FUN_000ada38(PlayerAI *obj, float *off)
{
  return Inside(obj, off) || InsideOuterBand(obj, off);
}
