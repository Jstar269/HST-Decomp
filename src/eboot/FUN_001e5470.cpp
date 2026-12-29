/* HSTMATCH module=EBOOT.BIN start=0x001e5470 end=0x001e54dc symbol=f__1OFv lang=c++ */
/* Ghidra pseudocode (hstgen.py tag p128a); corrected by an AI agent (Codex, gpt-6.3-astra): use the result scene animators and initial color; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

struct O : ResultScene {
  void f();
};
extern "C" void FUN_0021780c(float, float, void *, int);
extern "C" void FUN_00217834(void *, int, int, int);
void O::f()
{
  FUN_0021780c(2.0f, 1.0f, &anim6f8, 10);
  FUN_00217834(&anim6f8, -1, anim6f8.color0, 10);
  FUN_0021780c(2.0f, 1.0f, &anim784, 10);
}
