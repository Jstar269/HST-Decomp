/* HSTMATCH module=hstp_trans_main.prx start=0x001222a4 end=0x00122338 symbol=FUN_001222a4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the type of hst/wheel_state.h. The states without work are listed as in retail, which tests them; exact match verified; names and types await human review. */
#include "hst/wheel_state.h"

extern void FUN_00121f3c(WheelState *);

/* Leaves the old state and enters the new one; not every state has something to do. */
void FUN_001222a4(WheelState *self, int state)
{
  switch (self->unk3c) {
  case 0:
    break;
  case 1:
    break;
  case 3:
    self->unk4c = 0;
    break;
  }
  self->unk3c = state;
  switch (state) {
  case 0:
    FUN_00121f3c(self);
    break;
  case 1:
    self->unk4c = 0;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    self->unk5c = -1;
    self->unk60 = -1;
    self->unk64 = -1;
    self->unk6c = -1;
    self->unk40 = 0;
    break;
  case 3:
    break;
  }
}
