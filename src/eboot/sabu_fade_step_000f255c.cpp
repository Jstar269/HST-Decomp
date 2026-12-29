/* HSTMATCH module=EBOOT.BIN start=0x000f255c end=0x000f27a0 symbol=FUN_000f255c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array; exact match verified; names and types await human review. */
#include "hst/sabu_pane.h"
#include "hst/adhoc_net.h"
#include "hst/scene.h"
#include "hst/match_cfg.h"

extern "C" {
extern unsigned char DAT_003386b8;
extern Scene *DAT_003386b0;
extern AdhocNet *DAT_00338ac4;
extern MatchCfg *DAT_00338b44;
extern int FUN_000dbc54(MatchCfg *, int);
extern int FUN_00096c2c(Obj *, int);
extern void FUN_00103628(SabuPane *, bool);
extern void FUN_00103480(SabuPane *);
extern void FUN_00103128(SabuPane *);
extern float fabsf(float);
}

static inline float approach(float current, float target, float scale, float limit)
{
  float diff = target - current;
  if (fabsf(diff) >= limit)
    current = current + scale * diff;
  else
    current = target;
  return current;
}

/* Only the owning player keeps this pane. Each layer eases toward its requested opacity. */
extern "C" void FUN_000f255c(SabuPane *self)
{
  if (self->unk84 != 0) {
    return;
  }
  int idx;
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
    FUN_00103628(self, true);
    return;
  }
  unsigned char allowSecond = !FUN_000dbc54(DAT_00338b44, 1) && !FUN_000dbc54(DAT_00338b44, 3);
  unsigned char allowFirst = !FUN_000dbc54(DAT_00338b44, 2) && !FUN_000dbc54(DAT_00338b44, 3);
  unsigned char playerFlag = FUN_00096c2c(pl, 8);
  self->shown[0] = allowFirst && playerFlag;
  self->shown[1] = allowSecond;
  self->shown[2] = 1;
  for (int i = 0; i < SABU_LAYER_COUNT; i++) {
    float target;
    if ((self->mode == 0 || (self->mode == 1 && i == self->unk8c)) && self->shown[i] != 0) {
      target = 1.0f;
    } else {
      target = 0.0f;
    }
    float weight = approach(self->weight[i], target, 0.3f, 0.01f);
    self->weight[i] = weight;
    self->layer.item[i]->alpha = weight;
  }
  if (self->weight[0] > 0.0f || self->weight[1] > 0.0f || self->weight[2] > 0.0f) {
    FUN_00103480(self);
  }
  FUN_00103128(self);
  self->counter++;
}
