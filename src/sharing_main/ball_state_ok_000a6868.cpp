/* HSTMATCH module=hstp_trans_main.prx start=0x000a6868 end=0x000a69f0 symbol=FUN_000a6868 lang=c++ */
/* Reconstruction by an AI agent: clone of the source of ball_state_ok_000a4098.cpp in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the first test of the ball in a function with a reference to the path of its own; exact match verified; names and types await human review. */
#include "hst/ball.h"

struct Ctl {
  char pad0[0x88];
  Ball *h;
};
struct Gs {
  char pad0[0x5c];
  u8 f5c;
  char pad1[1];
  u8 f5e;
  u8 f5f;
  char pad2[0x84 - 0x60];
  u8 f84;
};
struct Obj {
  char pad0[0x144];
  int f144;
  char pad1[4];
  u8 f14c;
  char pad2[0x4f0 - 0x14d];
  int f4f0;
  char pad3[0x5a8 - 0x4f4];
  float f5a8;
  char pad4[0x800 - 0x5ac];
  int f800;
};

extern "C" Ctl *DAT_003e19f0;
extern "C" Gs *DAT_003e1e84;
extern "C" u8 DAT_003e19f8;

/* The ball flies along its path to the side of the character. */
static inline bool IsBallComing(const Obj *o, const Ball *h)
{
  const BallVec &path = h->vecA;
  if ((o->f144 ^ 1) == h->unk230 && (h->unk268 < (int)path.size) &&
      o->f5a8 * h->pos.z < 0.0f &&
      (DAT_003e1e84->f5c == 0 ||
       (DAT_003e19f8 == 0 &&
        (DAT_003e1e84->f84 != 0 || DAT_003e1e84->f5e != 0 ||
         DAT_003e1e84->f5f != 0)))) {
    return true;
  }
  return false;
}

extern "C" unsigned int FUN_000a6868(Obj *o, int param_2)
{
  Ball *h;

  if (o->f14c != 0 && o->f800 >= 0) {
    return 0;
  }
  if (param_2 != 0 && 0 < o->f4f0) {
    return 1;
  }
  if (o->f14c == 0) {
    return 1;
  }
  h = DAT_003e19f0->h;
  if (IsBallComing(o, h)) {
    return 1;
  }
  const BallVec &path = h->vecA;
  if (h->unk230 < 0) {
    return 1;
  }
  if ((h->unk268 < (int)path.size) &&
      (DAT_003e1e84->f5c == 0 ||
       (DAT_003e19f8 == 0 &&
        (DAT_003e1e84->f84 != 0 || DAT_003e1e84->f5e != 0 ||
         DAT_003e1e84->f5f != 0)))) {
    return 1;
  }
  return 0;
}
