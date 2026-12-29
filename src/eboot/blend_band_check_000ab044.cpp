/* HSTMATCH module=EBOOT.BIN start=0x000ab044 end=0x000ab458 symbol=FUN_000ab044 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Codex, gpt-6.3-astra): use PlayerAI swing level and character reach for the two bands; corrected by an AI agent (Claude Code, claude-opus-5-6): both helpers are plain early returns; the outer band calls the blended test again because it is a test of its own (0xa8de8 is that test out of line); exact match verified; names and types await human review. */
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

/* The test of the function 0xa8de8: within the full reach, but not within the blended one. */
static inline bool InsideOuterBand(PlayerAI *obj, float *off)
{
  if (fabsf(off[0]) < FUN_000b3c68(obj)->reachSide * 0.01f && !Inside(obj, off))
    return true;
  return false;
}

/* True when the offset is inside the blended band, or inside the plain band but not the blended one. */
extern "C" bool FUN_000ab044(PlayerAI *obj, float *off)
{
  return Inside(obj, off) || InsideOuterBand(obj, off);
}
