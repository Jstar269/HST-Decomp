/* HSTMATCH module=hstp_trans_main.prx start=0x000ce050 end=0x000ce1cc symbol=FUN_000ce050 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): share the controller and its two 0x34-byte tracks; exact match verified; names and types await human review. */
/* Countdown field at +0x1b0; when it reaches zero and no slot in [lo, hi] (stride 0x34, float at +0x10c) is
   non-zero the object is reset through four helpers; with the counter already zero a non-zero slot triggers
   0x59e58 and returns 1. */
#include "hst/actor_state.h"

extern "C" void FUN_0005fe20(TrackController *o, int a, float f);
extern "C" unsigned char FUN_000587ac(TrackController *o, int a, int b, float f);
extern "C" void FUN_00059ba8(TrackController *o, int a, float f);
extern "C" void FUN_00059d68(TrackController *o, int a);
extern "C" void FUN_00059e58(TrackController *o);

extern "C" int FUN_000ce050(TrackController *o)
{
  if (o->cnt > 0) {
    o->cnt = o->cnt - 1;
    if (o->cnt == 0) {
      if (!o->AnyActive()) {
        o->cnt = 0;
        FUN_0005fe20(o, 0, 0.0f);
        FUN_000587ac(o, 0, 0, 0.0f);
        o->fc4 = 1.0f;
        FUN_00059ba8(o, -1, 1.0f);
        o->fc4 = 1.0f;
        o->fd0 = 1.0f;
        FUN_00059d68(o, -1);
      }
    }
    return 0;
  }
  if (o->AnyActive()) {
    FUN_00059e58(o);
    o->f80 = o->tracks[0].value;
    return 1;
  }
  return 0;
}
