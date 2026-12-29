/* HSTMATCH module=hstp_trans_main.prx start=0x001c6440 end=0x001c64d4 symbol=FUN_001c6440 lang=c99 */
/* Clone of src/eboot/FUN_001b8754_001b8754.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/toggle_obj.h"

extern int DAT_003eaad8;
extern void FUN_001c2384(int *, float);
extern void FUN_001c2450(int *, int);

/* Switches the object on or off; the shared object is told once per transition (and faded on turn-off). */
void FUN_001c6440(ToggleObj *self, int on)
{
  if (on != 0 && self->off != 0) {
    FUN_001c2450(&DAT_003eaad8, on);
  }
  else if (on == 0) {
    if (self->off == 0) {
      FUN_001c2450(&DAT_003eaad8, on);
      FUN_001c2384(&DAT_003eaad8, 0.5f);
    }
  }
  self->off = ((on != 0) ^ 1);
}
