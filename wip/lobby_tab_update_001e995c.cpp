/* HSTMATCH module=EBOOT.BIN start=0x001e995c end=0x001e9c00 symbol=FUN_001e995c lang=c++ */
#pragma opt_strength_reduction off
#include "hst/lobby_slots.h"

extern LobbySlotRow DAT_002ec980[];
extern float DAT_002ed27c;
extern int DAT_002ed2b4;
extern int DAT_002ed2b8;
extern LobbySelection *DAT_00338b44;
extern "C" {
void FUN_000ee510(LobbySlotObj *, int, int, int, int);
void FUN_000ffb3c(LobbySlotObj *, int);
}

static inline float Clamp(float v, const int &lo, const int &hi)
{
  if (v < (float)lo)
    return (float)lo;
  if ((float)hi < v)
    return (float)hi;
  return v;
}

extern "C" void FUN_001e995c(LobbyOwner *p)
{
  int *cur;
  int ci;
  int *cp;
  int base;
  int *row;
  int j;
  int mask;
  int v;
  int idx;
  LobbySlotObj **sp;
  float f;
  int iv;
  int i;
  f = Clamp((float)p->frame - DAT_002ed27c, DAT_002ed2b4, DAT_002ed2b8);
  iv = (int)f;
  cur = &p->colBase[0][0];
  row = &p->rowBase[0];
  for (i = 0, base = 0x30; i < 2; i++, base += 3, cur += 6, row++) {
    mask = -(DAT_00338b44->selectedA == i);
    for (j = 0; j < 3; j++) {
      idx = j + base;
      v = *row + DAT_002ec980[idx].pos + (j == 0 ? mask : 0);
      sp = &p->slots[idx];
      (*sp)->posA = v;
      (*sp)->posB = v;
      FUN_000ffb3c(p->slots[idx], 0);
      FUN_000ee510(*sp, i, j, mask != 0 ? iv : 0, 1);
    }
    mask = -(DAT_00338b44->selectedB == i);
    ci = p->useIndex != 0 ? p->curIndex - 1 : 0;
    cp = cur + ci;
    for (j = 0; j < 3; j++) {
      idx = i * 3 + 0x36 + j;
      v = DAT_002ec980[idx].pos + *cp + (j == 0 ? mask : 0);
      sp = &p->slots[idx];
      (*sp)->posA = v;
      (*sp)->posB = v;
      FUN_000ffb3c(p->slots[idx], 0);
      FUN_000ee510(*sp, i + 2, j, mask != 0 ? iv : 0, 1);
    }
  }
  p->frame = p->frame + 1;
}
// NEAR (typed rewrite of wip/near_001e995c.cpp, include/hst/lobby_slots.h). Clamp(float, const int &, const int &) by
// non-volatile const refs gives retail's lw a0 + lwc1/cvt pair and the mtc1 a0 / bc1t tail (volatile did not).
// Prologue, the clamp, both inner bodies (stores, the two calls, the s3 slot pointer reload) match.
// Remaining: (1) retail enters each j loop with `b <test>` (bottom-tested, entry not folded) while MWCC folds the
// entry test for `j = 0; j < 3`: not reproduced by for/while/do/unsigned/short/ref/unroll-off probes.
// (2) saved registers: retail i=s0 (-> ours s1), (int)f=s1, row=s6, base=s7; second loop j=s5, mask=s4 (ours swapped).
// (3) i*3+54 of the second loop is hoisted and spilled to 56(sp) in ours, recomputed each pass in retail.
// near miss from lane hst-pkg-near-c (unreviewed)
