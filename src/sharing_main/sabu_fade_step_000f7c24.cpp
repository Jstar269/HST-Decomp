/* HSTMATCH module=hstp_trans_main.prx start=0x000f7c24 end=0x000f7e68 symbol=FUN_000f7c24 lang=c++ */
/* Clone of src/eboot/sabu_fade_step_000f255c.cpp (hstclone.py tag a1224c): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): reach the pane lists through their item array; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sabu_pane.h"
#include "hst/adhoc_net.h"
#include "hst/scene.h"
#include "hst/match_cfg.h"

extern "C" {
extern unsigned char DAT_003e19f8;
extern Scene *DAT_003e19f0;
extern AdhocNet *DAT_003e1e04;
extern MatchCfg *DAT_003e1e84;
extern int FUN_000dfc74(MatchCfg *, int);
extern int FUN_00098d64(Obj *, int);
extern void FUN_00108f54(SabuPane *, bool);
extern void FUN_00108dac(SabuPane *);
extern void FUN_00108a2c(SabuPane *);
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
extern "C" void FUN_000f7c24(SabuPane *self)
{
  if (self->unk84 != 0) {
    return;
  }
  int idx;
  if (DAT_003e19f8 != 0) {
    if (DAT_003e1e04 == 0) {
      idx = 0;
    } else {
      idx = DAT_003e1e04->unk198;
    }
  } else {
    idx = 0;
  }
  Obj *pl = DAT_003e19f0->players[idx];
  if (idx != DAT_003e1e84->unk50) {
    self->unk84 = 1;
    FUN_00108f54(self, true);
    return;
  }
  unsigned char allowSecond = !FUN_000dfc74(DAT_003e1e84, 1) && !FUN_000dfc74(DAT_003e1e84, 3);
  unsigned char allowFirst = !FUN_000dfc74(DAT_003e1e84, 2) && !FUN_000dfc74(DAT_003e1e84, 3);
  unsigned char playerFlag = FUN_00098d64(pl, 8);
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
    FUN_00108dac(self);
  }
  FUN_00108a2c(self);
  self->counter++;
}
