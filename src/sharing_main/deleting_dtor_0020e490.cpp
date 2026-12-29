/* HSTMATCH module=hstp_trans_main.prx start=0x0020e490 end=0x0020e58c symbol=FUN_0020e490 lang=c++ */
/* Clone of src/eboot/deleting_dtor_001ffcc0.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: the global tested before FUN_000009e4 is that call's argument (Ghidra dropped it, so retail loads it into a0); readability pass; exact match verified; names and types await human review. */
#include "hst/regulation_menu.h"

extern "C" {
extern void *DAT_003f347c;
extern void FUN_000009e4(void *);
extern void FUN_00000a00(...);
extern int FUN_0022667c(Animator *,int);
}
struct VC_0 { virtual ~VC_0(); };

/* Deleting destructor: free the unit list, delete the layout, destroy the animators (last first), free when flags > 0. */
extern "C" RegulationMenu * FUN_0020e490(RegulationMenu *self,short flags)
{
  int *layout;
  
  if (self != 0) {
    if (DAT_003f347c) {
      FUN_000009e4(DAT_003f347c);
      DAT_003f347c = 0;
    }
    layout = (int *)self->layout;
    if (layout != (int *)0x0) {
      delete ((VC_0 *)(layout));
      self->layout = 0;
    }
    FUN_0022667c(&self->anims[8],0xffffffff);
    FUN_0022667c(&self->anims[7],0xffffffff);
    FUN_0022667c(&self->anims[6],0xffffffff);
    FUN_0022667c(&self->anims[5],0xffffffff);
    FUN_0022667c(&self->anims[4],0xffffffff);
    FUN_0022667c(&self->anims[3],0xffffffff);
    FUN_0022667c(&self->anims[2],0xffffffff);
    FUN_0022667c(&self->anims[1],0xffffffff);
    FUN_0022667c(&self->anims[0],0xffffffff);
    if (0 < flags) {
      FUN_00000a00(self);
    }
  }
  return self;
}
