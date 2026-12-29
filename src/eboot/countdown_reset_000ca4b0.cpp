/* HSTMATCH module=EBOOT.BIN start=0x000ca4b0 end=0x000ca62c symbol=FUN_000ca4b0 lang=c++ */
/* Clone of src/sharing_main/countdown_reset_000ce050.cpp (hstclone.py tag s10170049g1r1e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): share the controller and its two 0x34-byte tracks; exact match verified; names and types await human review. */
/* Countdown field at +0x1b0; when it reaches zero and no slot in [lo, hi] (stride 0x34, float at +0x10c) is
   non-zero the object is reset through four helpers; with the counter already zero a non-zero slot triggers
   0x59e58 and returns 1. */
#include "hst/actor_state.h"

extern "C" void FUN_0005f030(TrackController *o, int a, float f);
extern "C" unsigned char FUN_00057b58(TrackController *o, int a, int b, float f);
extern "C" void FUN_00058ec4(TrackController *o, int a, float f);
extern "C" void FUN_00059084(TrackController *o, int a);
extern "C" void FUN_00059174(TrackController *o);

extern "C" int FUN_000ca4b0(TrackController *o)
{
  if (o->cnt > 0) {
    o->cnt = o->cnt - 1;
    if (o->cnt == 0) {
      if (!o->AnyActive()) {
        o->cnt = 0;
        FUN_0005f030(o, 0, 0.0f);
        FUN_00057b58(o, 0, 0, 0.0f);
        o->fc4 = 1.0f;
        FUN_00058ec4(o, -1, 1.0f);
        o->fc4 = 1.0f;
        o->fd0 = 1.0f;
        FUN_00059084(o, -1);
      }
    }
    return 0;
  }
  if (o->AnyActive()) {
    FUN_00059174(o);
    o->f80 = o->tracks[0].value;
    return 1;
  }
  return 0;
}
