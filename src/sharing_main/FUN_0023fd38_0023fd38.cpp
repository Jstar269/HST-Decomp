/* HSTMATCH module=hstp_trans_main.prx start=0x0023fd38 end=0x0023fddc symbol=FUN_0023fd38 lang=c++ */
/* Clone of src/eboot/FUN_0022fc38_0022fc38.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/stateful_pane.h"

extern "C" {
extern u32 DAT_003f3b4c;
extern StateMgr * DAT_003f469c;
extern void FUN_00108aec(void *);
extern void FUN_0016a4b4(void *);
extern void FUN_002a2db8(u32);
}

/* State 5: call FUN_002a2db8 on the global; otherwise, unless the object at DAT_003f469c is busy (busy),
   refresh the pane, its sub record and (when the flag is set) slot 3 of node 214. */
extern "C" void FUN_0023fd38(StatefulPane *self)
{
  if (self->state == 5) {
    FUN_002a2db8(DAT_003f3b4c);
  }
  else if ((DAT_003f469c == 0) || (DAT_003f469c->busy == 0)) {
    FUN_00108aec(self);
    if (self->sub != 0) {
      FUN_0016a4b4(self->sub);
    }
    if ((self->unk54 != 0) && (self->node214 != 0)) {
      self->node214->slot3();
    }
  }
}
