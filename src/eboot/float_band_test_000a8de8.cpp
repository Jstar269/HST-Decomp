/* HSTMATCH module=EBOOT.BIN start=0x000a8de8 end=0x000a902c symbol=FUN_000a8de8 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the blended reach is the inline helper of blend_band_check_000ab044.cpp, which holds this test inlined; exact match verified; names and types await human review. */
#pragma inline_depth(8)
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

/* True when the ball is within the blended reach: the reach shrinks with the time it is met too early or too late. */
static inline bool Inside(PlayerAI *obj, float *off)
{
  float v;
  float res;
  float av;
  float w2;
  float w1;
  float blend;

  v = off[2] - DAT_0034129c * 0.01f;
  res = 0.0f;
  av = fabsf(v);
  if (av > FUN_001621c0(DAT_00341120, 0) * 0.01f) {
    int sign;
    float w;
    float q;
    if (v < 0.0f) {
      sign = -1;
    } else {
      sign = 1;
    }
    w = v - (float)sign * (FUN_001621c0(DAT_00341120, 0) * 0.01f);
    if (w > 0.0f) {
      q = w / (DAT_00341294 * 0.01f * (float)DAT_00341284);
    } else {
      q = w / (DAT_00341294 * 0.01f * (float)DAT_00341288);
    }
    res = Min(q, DAT_002d46ac);
  }
  w1 = FUN_00164474(FUN_000b3c68(obj), obj->swingLevel) * 0.01f;
  w2 = FUN_0016442c(FUN_000b3c68(obj), obj->swingLevel) * 0.01f;
  blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b3c68(obj)->reachSide * 0.01f);
  if (fabsf(off[0]) < blend)
    return true;
  return false;
}

/* True when the offset is within the full reach, but not within the blended one. */
extern "C" bool FUN_000a8de8(PlayerAI *obj, float *off)
{
  if (fabsf(off[0]) < FUN_000b3c68(obj)->reachSide * 0.01f && !Inside(obj, off))
    return true;
  return false;
}
