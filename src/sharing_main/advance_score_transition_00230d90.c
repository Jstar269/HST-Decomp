/* HSTMATCH module=hstp_trans_main.prx start=0x00230d90 end=0x0023100c symbol=FUN_00230d90 lang=c99 */
/* Clone of src/eboot/advance_score_transition_0022181c.c (hstclone.py tag c015707) corrected by an AI agent (Codex, gpt-6.3-astra): guarded the timer update and read the pad button and animation fields directly; corrected by an AI agent (Claude Code, claude-opus-5-6): read the three values in order; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/lay_pane.h"

#include "hst/pad_state.h"

extern PadState *DAT_003751d4;
extern int DAT_0039835c; /* hold check starts this many frames (plus a margin) in */
extern int DAT_00398360; /* timer value at which the animation ends */
extern float DAT_00399160;
extern float DAT_00399164;
extern u8 DAT_003eaad8;
extern float DAT_003f3580;
extern float DAT_003f3584;
extern float FUN_0000bd44(float param_1);
extern float FUN_000f3560(float param_1,float param_2,float param_3,float param_4);
extern void FUN_00105470(void *, int);
extern void FUN_00108a2c(void *);
extern void FUN_00108dac(void *);
extern void FUN_00108f54(void *, int);
extern int FUN_001bfc3c(void *, int);

/* Per-frame update: ease the entries towards the goals of the current phase, advance the timer, finish at the limit. */
void FUN_00230d90(PaneB *self)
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
      x_goal = FUN_000f3560(input,0.0f,DAT_00399164,0.01f);
      y_goal = FUN_000f3560(y_cur,0.0f,DAT_00399164,0.01f);
      s_goal = FUN_000f3560(s_cur,1.0f,DAT_00399164,0.01f);
    }
    else {
      x_goal = FUN_000f3560(input,-DAT_003f3580,DAT_00399164,0.01f);
      y_goal = FUN_000f3560(y_cur,-DAT_003f3584,DAT_00399164,0.01f);
      s_goal = FUN_000f3560(s_cur,DAT_00399160,DAT_00399164,0.01f);
    }
    for (i = 0; i < 2; i++) {
      eased = FUN_0000bd44(x_goal);
      self->ent[i]->unk60 = eased;
      eased = FUN_0000bd44(y_goal);
      self->ent[i]->unk64 = eased;
      self->ent[i]->unk78 = s_goal;
    }
    FUN_00108dac(self);
    if (self->timer >= DAT_0039835c + 0x14 && self->hold != 0) {
      FUN_00105470(self->handle[0],0);
      FUN_00105470(self->handle[1],0);
      if (DAT_003751d4->byte8b.st1 == 0) {
        FUN_001bfc3c(&DAT_003eaad8,3);
        self->hold = 0;
        self->timer = PANE_TIMER_SPLIT;
      }
    } else {
      FUN_00105470(self->handle[0],1);
      FUN_00105470(self->handle[1],1);
      self->timer = self->timer + 1;
    }
    if (!(self->timer < DAT_00398360)) {
      FUN_00108f54(self,1);
      self->unk54 = 1;
      self->timer = PANE_TIMER_IDLE;
    }
  }
  FUN_00108a2c(self);
}
