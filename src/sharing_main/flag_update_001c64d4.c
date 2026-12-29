/* HSTMATCH module=hstp_trans_main.prx start=0x001c64d4 end=0x001c657c symbol=FUN_001c64d4 lang=c99 */
/* Clone of src/eboot/flag_update_001b87e8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: readability pass; exact match verified; names and types await human review. */
#include "hst/toggle_obj.h"

extern u8 DAT_003eaad8;
extern void FUN_001c2384(int *,float);
extern int FUN_001c2514(int *,int);

/* Switches the object on or off; the shared object is told once per transition (and faded when with_fade). */
void FUN_001c64d4(ToggleObj *self,int on,int with_fade)
{
  if (on != 0 && self->off != 0) {
    FUN_001c2514((int *)&DAT_003eaad8,on);
  } else if (on == 0 && self->off == 0) {
    FUN_001c2514((int *)&DAT_003eaad8,on);
    if (with_fade != 0) {
      FUN_001c2384((int *)&DAT_003eaad8,0.5f);
    }
  }
  self->off = !on;
}
