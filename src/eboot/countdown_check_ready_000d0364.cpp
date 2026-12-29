/* HSTMATCH module=EBOOT.BIN start=0x000d0364 end=0x000d0580 symbol=FUN_000d0364 lang=c++ */
/* Clone of src/sharing_main/countdown_check_ready_000d3f60.cpp (hstclone.py tag s10170158a2r1e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): share the controller and its two 0x34-byte tracks; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (the countdown part follows src/sharing_main/countdown_reset_000ce050.cpp); exact match verified; names and types await human review. */
/* Countdown at +0x1b0 as in 0xce050; with the counter at zero and an active slot, a second inlined search over slots [lo, hi] (pointer at +0xf4 -> float at +8 against the float at +0x104) decides between the finish path (0x59ca4, 0x5ff00, return 1) and the retry path (0x5fec8, 0x59e58). The loop bound is read through the trivial getter Last() as in 0xce050. Names provisional. */
#include "hst/actor_state.h"

extern "C" void FUN_0005f030(TrackController *o, int a, float f);
extern "C" unsigned char FUN_00057b58(TrackController *o, int a, int b, float f);
extern "C" void FUN_00058ec4(TrackController *o, int a, float f);
extern "C" void FUN_00059084(TrackController *o, int a);
extern "C" void FUN_00059174(TrackController *o);
extern "C" void FUN_00058fc0(TrackController *o, int a);
extern "C" void FUN_0005f0d8(TrackController *o);
extern "C" void FUN_0005f110(float f, TrackController *o);

extern "C" int FUN_000d0364(TrackController *o)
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
    if (o->AllReady()) {
      FUN_00058fc0(o, -1);
      FUN_0005f110(0.0f, o);
      o->fd0 = 0.0f;
      return 1;
    }
    FUN_0005f0d8(o);
    FUN_00059174(o);
    o->f80 = o->tracks[0].value;
  }
  return 0;
}
