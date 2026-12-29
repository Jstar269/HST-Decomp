/* HSTMATCH module=EBOOT.BIN start=0x0021f338 end=0x0021f59c symbol=FUN_0021f338 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag km4 near miss, wip/near_0021f338.cpp) corrected by an AI agent (Codex, gpt-6.3-astra): guarded the timer update and read the pad button and animation fields directly; corrected by an AI agent (Claude Code, claude-opus-5-6): read the three values in order; exact match verified; names and types await human review. */
#pragma opt_strength_reduction on
#include "hst/types.h"
#include "hst/status_overlay.h"

#include "hst/pad_state.h"

extern PadState *DAT_002cfc8c;
extern int DAT_002eff90;
extern int DAT_002eff94;
extern float DAT_002f091c;
extern float DAT_0034a1c0;
extern float DAT_0034a1c4;
extern float DAT_0034a1d0;
extern u8 DAT_0034179c;
extern float FUN_0000bd2c(float value);
extern float FUN_000ede98(float current,float target,float rate,float eps);
extern void FUN_000ffb3c(void *, int);
extern void FUN_00103128(void *);
extern void FUN_00103480(void *);
extern void FUN_00103628(void *, int);
extern int FUN_001b1c44(void *, int);
extern int FUN_001b1f7c(void *, int);

/* Per-frame update: drop a finished sound handle, ease the entity toward its target values, advance the
   timer (or hold it) and finish the overlay when the timer reaches its limit. */
void FUN_0021f338(StatusOverlay *self)
{
  int timer;
  int sound;
  OverlayEntity *src;
  float next60;
  float v64;
  float v78;
  float v60;

  sound = self->sound;
  if (sound >= 0 && FUN_001b1f7c(&DAT_0034179c, sound) == 0) {
    self->sound = -1;
  }
  timer = self->timer;
  if (timer >= 0) {
    src = self->ent;
    v60 = src->unk60;
    v64 = src->unk64;
    v78 = src->unk78;
    if (timer < OVERLAY_OUT_PHASE) {
      next60 = FUN_000ede98(v60,0.0f,DAT_002f091c,0.01f);
      v64 = FUN_000ede98(v64,0.0f,DAT_002f091c,0.01f);
      v78 = FUN_000ede98(v78,1.0f,DAT_002f091c,0.01f);
    }
    else {
      next60 = FUN_000ede98(v60,-DAT_0034a1c0,DAT_002f091c,0.01f);
      v64 = FUN_000ede98(v64,-DAT_0034a1c4,DAT_002f091c,0.01f);
      v78 = FUN_000ede98(v78,DAT_0034a1d0,DAT_002f091c,0.01f);
    }
    next60 = FUN_0000bd2c(next60);
    self->ent->unk60 = next60;
    v64 = FUN_0000bd2c(v64);
    self->ent->unk64 = v64;
    self->ent->unk78 = v78;
    FUN_00103480(self);
    if (self->timer >= DAT_002eff90 + OVERLAY_HOLD_DELAY && self->hold != 0) {
      FUN_000ffb3c(self->widget,0);
      if (DAT_002cfc8c->byte8b.st1 == 0) {
        FUN_001b1c44(&DAT_0034179c,3);
        self->hold = 0;
        self->timer = OVERLAY_OUT_PHASE;
      }
    } else {
      FUN_000ffb3c(self->widget,1);
      self->timer = self->timer + 1;
    }
    if (!(self->timer < DAT_002eff94)) {
      FUN_00103628(self,1);
      self->done = 1;
      self->timer = -1;
    }
  }
  FUN_00103128(self);
}
