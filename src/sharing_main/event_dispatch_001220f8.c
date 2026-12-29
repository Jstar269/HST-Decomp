/* HSTMATCH module=hstp_trans_main.prx start=0x001220f8 end=0x001222a4 symbol=FUN_001220f8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the state is passed to FUN_00117c74, which takes it; exact match verified; names and types await human review. */
#include "hst/wheel_state.h"

struct Host {
    char pad0[0x3c];
    int unk3c;
};
extern struct Host *DAT_003e19f0;

extern void FUN_0001ef24(WheelState *, int, int);
extern void FUN_001222a4(WheelState *, int);
extern void FUN_00122cc4(WheelState *);

/* Handles an event code by updating the wheel state; always returns 0. */
int FUN_001220f8(WheelState *self, int event)
{
  switch (event) {
  case 0:
    FUN_001222a4(self, 0);
    break;
  case 8:
    FUN_001222a4(self, 1);
    break;
  case 0x14:
    if (DAT_003e19f0->unk3c != 7)
      self->unk50 = self->unk58 + 1;
    break;
  case 0xe:
    FUN_00122cc4(self);
    FUN_001222a4(self, 3);
    break;
  case 0xa:
    FUN_001222a4(self, 2);
    break;
  case 0xb:
    FUN_001222a4(self, 4);
    break;
  case 0xc:
    FUN_001222a4(self, 4);
    break;
  case 0x12:
    self->unk4c = 0;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    self->unk5c = -1;
    self->unk60 = -1;
    self->unk64 = -1;
    self->unk6c = -1;
    self->unk40 = 0;
    FUN_0001ef24(self, 0, 0);
    FUN_0001ef24(self, 1, 0);
    FUN_0001ef24(self, 2, 0);
    break;
  case 0x18:
    self->unk3c = 4;
    FUN_0001ef24(self, 0, 1);
    FUN_0001ef24(self, 1, 1);
    FUN_0001ef24(self, 2, 1);
    break;
  }
  return 0;
}
