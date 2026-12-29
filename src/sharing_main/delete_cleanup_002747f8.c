/* HSTMATCH module=hstp_trans_main.prx start=0x002747f8 end=0x002748bc symbol=FUN_002747f8 lang=c99 */
/* Clone of src/eboot/delete_cleanup_0026397c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v0c) corrected by an AI agent: typed the float argument and deallocation receiver; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/screen_obj.h"

extern u8 DAT_003b2d94;
extern u32 DAT_003daec4;
extern u32 DAT_003ea8ec;
extern void FUN_00000a00(u32 *);
extern void FUN_0006433c(float,u32);
extern void FUN_00108f54(u32, int);
extern u32 * FUN_00268630();
extern u32 * FUN_0026f428();

/* Screen deleting destructor: clear the panel flags, destroy the ring member and the base, free when delete_flag is positive. */
ScreenObj * FUN_002747f8(ScreenObj *self,short delete_flag)
{
  if (self != (ScreenObj *)0x0) {
    self->vtable = &DAT_003b2d94;
    FUN_0006433c(203000.0f,DAT_003daec4);
    FUN_00108f54(DAT_003ea8ec,1);
    self->panel->unk616 = 0;
    self->panel->unk736 = 0;
    self->panel->unk856 = 0;
    self->panel->unk617 = 0;
    self->panel->unk737 = 0;
    self->panel->unk857 = 0;
    FUN_0026f428(&self->ring,-1);
    FUN_00268630(self,0);
    if (0 < delete_flag) {
      FUN_00000a00((u32 *)self);
    }
  }
  return self;
}
