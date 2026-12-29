/* HSTMATCH module=hstp_trans_main.prx start=0x001f3688 end=0x001f36f4 symbol=f__1OFv lang=c++ */
/* Clone of src/eboot/FUN_001e5470.cpp (hstclone.py tag u6cr4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the result scene animators and initial color; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

struct O : ResultScene {
  void f();
};
extern "C" void FUN_002268b4(float, float, void *, int);
extern "C" void FUN_002268dc(void *, int, int, int);
void O::f()
{
  FUN_002268b4(2.0f, 1.0f, &anim6f8, 10);
  FUN_002268dc(&anim6f8, -1, anim6f8.color0, 10);
  FUN_002268b4(2.0f, 1.0f, &anim784, 10);
}
