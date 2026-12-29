/* HSTMATCH module=hstp_trans_main.prx start=0x00197250 end=0x00197338 symbol=FUN_00197250 lang=c99 */
/* Clone of src/eboot/state_update_dispatch_0018ab04.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: the if/else-if chain on the state rewritten as a switch with cases 0..4 in source order (empty case 4); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/phase_screen.h"

#define PAD_BUTTON_CONFIRM 0x4000 /* button mask polled for the confirm press */

enum {
  PHASE_BLEND_IN = 0,
  PHASE_2 = 1,
  PHASE_3 = 2,
  PHASE_4 = 3,
  PHASE_IDLE = 4
};

extern u32 DAT_003751d4;
extern u8 FUN_0001e7a0();
extern void FUN_00105470();
extern void FUN_00108a2c();
extern void FUN_00108dac();
extern void FUN_00197338();
extern void FUN_00197458();
extern void FUN_0019791c();
extern void FUN_00197a08();

/* Per-frame update: show/hide the widget, poll the confirm button, run the current phase. */
void FUN_00197250(PhaseScreen *self)
{
  u8 pressed;
  int phase;
  u32 show;
  
  show = (u32)(self->phase != PHASE_3);
  if (show == 0) {
    show = (u32)(0 < self->unk60);
  }
  FUN_00105470(self->unk74,show);
  pressed = FUN_0001e7a0(DAT_003751d4,self->input,PAD_BUTTON_CONFIRM);
  self->confirm = pressed;
  phase = self->phase;
  switch (phase) {
  case PHASE_BLEND_IN:
    FUN_00197338(self);
    break;
  case PHASE_2:
    FUN_00197458(self);
    break;
  case PHASE_3:
    FUN_0019791c(self);
    break;
  case PHASE_4:
    FUN_00197a08(self);
    break;
  case PHASE_IDLE:
    break;
  }
  FUN_00108dac(self);
  FUN_00108a2c(self);
}
