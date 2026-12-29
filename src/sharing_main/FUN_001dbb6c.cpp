/* HSTMATCH module=hstp_trans_main.prx start=0x001dbb6c end=0x001dbc38 symbol=FUN_001dbb6c lang=c++ */
/* Clone of src/eboot/FUN_001cd490.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a6) corrected by an AI agent: preserve the positive guard and type the global manager virtual dispatch; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

struct Manager { virtual void f0(); virtual void f1(); };
extern "C" {
  extern Manager *DAT_003e48c0;
  void FUN_0013936c(...);
  void FUN_0013a948(...);
}

/* value > 0 sets the state flag and notifies the manager; otherwise it clears it and, depending on mode, notifies or shuts the manager down. */
extern "C" int FUN_001dbb6c(FlowOwner *self, int value, int mode, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8)
{
  FlowState *state;
  if (value > 0) {
    self->state->unk60 = 1;
    if (DAT_003e48c0 != 0) {
      FUN_0013936c((int)DAT_003e48c0, 4, value, mode, arg5, arg6, arg7, arg8);
    }
  } else {
    state = self->state;
    state->unk60 = 0;
    state->sub->unk6d = 1;
    if (DAT_003e48c0 != 0 && mode > 0) {
      FUN_0013936c((int)DAT_003e48c0, 0, 0, 0, arg5, arg6, arg7, arg8);
    }
    if (mode == 2 && DAT_003e48c0 != 0) {
      DAT_003e48c0->f1();
      FUN_0013a948((int)DAT_003e48c0);
    }
  }
}
