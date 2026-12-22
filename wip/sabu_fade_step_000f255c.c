/* HSTMATCH module=EBOOT.BIN start=0x000f255c end=0x000f27a0 symbol=FUN_000f255c lang=c99 */
#include "hst/sabu_fade_pane.h"
#include "hst/adhoc_net.h"
#include "hst/scene.h"
#include "hst/match_cfg.h"

extern unsigned char DAT_003386b8;
extern Scene *DAT_003386b0;
extern AdhocNet *DAT_00338ac4;
extern MatchCfg *DAT_00338b44;
extern int FUN_000dbc54(MatchCfg *, int);
extern unsigned char FUN_00096c2c(Obj *, int);
extern void FUN_00103628(SabuFadePane *, int);
extern void FUN_00103480(SabuFadePane *);
extern void FUN_00103128(SabuFadePane *);
extern float fabsf(float);
static inline float approach(float current, float target, float scale, float limit)
{
    float diff = target - current;
    if (fabsf(diff) >= limit)
        current = current + scale * diff;
    else
        current = target;
    return current;
}


void FUN_000f255c(SabuFadePane *self)
{
  if (self->unk84 != 0) {
    return;
  }
  int idx = 0;
  if (DAT_003386b8 != 0) {
    if (DAT_00338ac4 == 0) {
      idx = 0;
    } else {
      idx = DAT_00338ac4->unk198;
    }
  } else {
    idx = 0;
  }
  Obj *pl = DAT_003386b0->players[idx];
  if (idx != DAT_00338b44->unk50) {
    self->unk84 = 1;
    FUN_00103628(self, 1);
    return;
  }
  unsigned char s0 = !FUN_000dbc54(DAT_00338b44, 1) && !FUN_000dbc54(DAT_00338b44, 3);
  unsigned char s3 = !FUN_000dbc54(DAT_00338b44, 2) && !FUN_000dbc54(DAT_00338b44, 3);
  unsigned char v = (unsigned char)FUN_00096c2c(pl, 8);
  self->shown[0] = v && s3;
  self->shown[1] = s0;
  self->shown[2] = 1;
  for (int i = 0; i < 3; i++) {
    float f7;
    if ((self->mode == 0 || (self->mode == 1 && i == self->unk8c)) && self->shown[i] != 0) {
      f7 = 1.0f;
    } else {
      f7 = 0.0f;
    }
    f7 = approach(self->weight[i], f7, 0.3f, 0.01f);
    self->weight[i] = f7;
    self->layer[i]->alpha = f7;
  }
  if (self->weight[0] > 0.0f || self->weight[1] > 0.0f || self->weight[2] > 0.0f) {
    FUN_00103480(self);
  }
  FUN_00103128(self);
  self->counter = self->counter + 1;
}
// hst-hud-near lane (~36 compiles): 143/145 words, 90 differ -> 145/145, 3 differ (typed rewrite: no pointer+offset casts).
// Types: include/hst/sabu_fade_pane.h (new; same object as SabuPane with float weights), MatchCfg.unk50 added in match_cfg.h, Scene.players, AdhocNet.unk198.
// Found: (1) `Obj *pl = DAT_003386b0->players[idx];` BEFORE the `idx != DAT_00338b44->unk50` guard gives retail's hoisted sll/addu and the s1 load in the beq slot.
// (2) The weight easing is the inline `approach(cur, target, 0.3f, 0.01f)` of 0xf1c7c (if/else form) -> plain bc1t; (3) the target is
//   `if ((mode == 0 || (mode == 1 && i == sel)) && shown[i]) f7 = 1.0f; else f7 = 0.0f;` (one condition, not nested ifs).
// Left (3 words): retail tests `s3` first and keeps v in v1: `sltu v0,zero,s3 ; beqzl ; ... sltu v0,zero,v1`, with `andi s3,v0,0xff` at the definition.
//   `s3 && v` leaves s3 without the andi at its definition (8 words); `v && s3` gets the andi but tests v first (3 words).
// Ruled out: bool/int types, inline Neither(), declaration order (5 perms), casts, ternary/if forms of s3, `s3 ? v != 0 : 0`.
// near miss from lane hst-hud-near (unreviewed)
