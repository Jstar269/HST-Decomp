/* HSTMATCH module=hstp_trans_main.prx start=0x00132fcc end=0x00133034 symbol=FUN_00132fcc lang=c99 */
/* Clone of src/eboot/set_flag_release_00127d5c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: flag and parameter as unsigned char (lbu/andi), float first argument 0.0f (mtc1 zero) with the pointer in a0 (prototype void(float, void *)); readability pass; exact match verified; names and types await human review. */
#include "hst/motion_obj.h"

extern void FUN_0005ff00(float, void *);

/* Change the flag; when it turns off with no stored value, reset the linked object. */
void FUN_00132fcc(MotionObj *self, unsigned char flag)
{
  if (flag != self->flag339) {
    self->flag339 = flag;
    self->unk33c = 0;
    if (((self->flag339 == 0) && (self->unk198 == 0)) &&
       (self->unk50 != 0)) {
      FUN_0005ff00(0.0f, self->unk50);
      self->unk198 = 0;
    }
  }
}
