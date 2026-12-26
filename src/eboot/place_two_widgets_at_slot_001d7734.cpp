/* HSTMATCH module=EBOOT.BIN start=0x001d7734 end=0x001d7a14 symbol=FUN_001d7734 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Matching idioms: `!((lt != 0) ^ 1)` on a precomputed int `lt = st < 3` (a plainer `if (!b && lt)` or `b || st >= 3` changes the
   first call's layout); `bool` second parameter of FUN_000ffb3c (an int parameter adds an `andi a1,v0,0xff`); the second slot
   pointer's centre is `(short)(int)((float)cy2 + 30.0f)`. Same CenterX/MidX helpers as src/eboot/recenter_rects_0026b2f0.cpp. */
#include "hst/wheel_slots.h"

struct Mgr { char pad[0x80]; char sub[1]; };
extern Mgr *DAT_003415a8;

extern "C" bool FUN_0026ef04();
extern "C" int FUN_0026f4e4(void *);
extern "C" void FUN_000ffb3c(Rect *, bool);
extern "C" void FUN_0027fc70(Sub *, Rect *, int);

extern "C" void FUN_001d7734(Wheel *self)
{
  bool b = !(FUN_0026ef04() != 0);
  unsigned st = self->state;
  bool show = true;
  int lt = st < 3;
  if (!b) { if (!((lt != 0) ^ 1)) show = false; }
  FUN_000ffb3c(self->w1, show);
  int idx = (self->count + 3 - self->cur) % self->count;
  Rect *r = self->rects[idx];
  short cy = r->y0 + 3;
  short cx = MidX(r);
  CenterAt(self->w1, cx, cy);
  FUN_0027fc70(&self->sub, self->w1, 1);
  bool c = false;
  if (b) {
    if (FUN_0026f4e4(DAT_003415a8->sub) != 0) c = true;
  }
  bool s = false;
  if (self->state < 6 && ((1 << self->state) & 0x29)) s = true;
  FUN_000ffb3c(self->w2, !(c && s) || idx != 0);
  r = self->rects[idx];
  short cy2 = MidY(r);
  short cx2 = MidX(r);
  CenterAt(self->w2, cx2, (short)(int)((float)cy2 + 30.0f));
}
