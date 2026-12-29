/* HSTMATCH module=EBOOT.BIN start=0x0022181c end=0x00221a98 symbol=FUN_0022181c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): guarded the timer update and read the pad button and animation fields directly; corrected by an AI agent (Claude Code, claude-opus-5-6): read the three values in order; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/lay_pane.h"

#include "hst/pad_state.h"

extern PadState *DAT_002cfc8c;
extern int DAT_002eff90; /* hold check starts this many frames (plus a margin) in */
extern int DAT_002eff94; /* timer value at which the animation ends */
extern float DAT_002f0d94;
extern float DAT_002f0d98;
extern u8 DAT_0034179c;
extern float DAT_0034a250;
extern float DAT_0034a254;
extern float FUN_0000bd2c(float param_1);
extern float FUN_000ede98(float param_1,float param_2,float param_3,float param_4);
extern void FUN_000ffb3c(void *, int);
extern void FUN_00103128(void *);
extern void FUN_00103480(void *);
extern void FUN_00103628(void *, int);
extern int FUN_001b1c44(void *, int);

/* Per-frame update: ease the entries towards the goals of the current phase, advance the timer, finish at the limit. */
void FUN_0022181c(PaneB *self)
{
  PaneEnt *first;
  int i;
  float x_goal;
  float eased;
  float y_goal;
  float s_goal;
  float input;
  float y_cur;
  float s_cur;

  if (self->timer >= 0) {
    first = self->ent[0];
    input = first->unk60;
    y_cur = first->unk64;
    s_cur = first->unk78;
    if (self->timer < PANE_TIMER_SPLIT) {
      x_goal = FUN_000ede98(input,0.0f,DAT_002f0d98,0.01f);
      y_goal = FUN_000ede98(y_cur,0.0f,DAT_002f0d98,0.01f);
      s_goal = FUN_000ede98(s_cur,1.0f,DAT_002f0d98,0.01f);
    }
    else {
      x_goal = FUN_000ede98(input,-DAT_0034a250,DAT_002f0d98,0.01f);
      y_goal = FUN_000ede98(y_cur,-DAT_0034a254,DAT_002f0d98,0.01f);
      s_goal = FUN_000ede98(s_cur,DAT_002f0d94,DAT_002f0d98,0.01f);
    }
    for (i = 0; i < 2; i++) {
      eased = FUN_0000bd2c(x_goal);
      self->ent[i]->unk60 = eased;
      eased = FUN_0000bd2c(y_goal);
      self->ent[i]->unk64 = eased;
      self->ent[i]->unk78 = s_goal;
    }
    FUN_00103480(self);
    if (self->timer >= DAT_002eff90 + 0x14 && self->hold != 0) {
      FUN_000ffb3c(self->handle[0],0);
      FUN_000ffb3c(self->handle[1],0);
      if (DAT_002cfc8c->byte8b.st1 == 0) {
        FUN_001b1c44(&DAT_0034179c,3);
        self->hold = 0;
        self->timer = PANE_TIMER_SPLIT;
      }
    } else {
      FUN_000ffb3c(self->handle[0],1);
      FUN_000ffb3c(self->handle[1],1);
      self->timer = self->timer + 1;
    }
    if (!(self->timer < DAT_002eff94)) {
      FUN_00103628(self,1);
      self->unk54 = 1;
      self->timer = PANE_TIMER_IDLE;
    }
  }
  FUN_00103128(self);
}
