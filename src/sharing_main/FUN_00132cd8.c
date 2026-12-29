/* HSTMATCH module=hstp_trans_main.prx start=0x00132cd8 end=0x00132d30 symbol=FUN_00132cd8 lang=c99 */
/* Clone of src/eboot/FUN_00127a68.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the member argument Ghidra dropped from the call restored, the float prototype given, and the comma condition split into nested ifs; readability pass; exact match verified; names and types await human review. */
#include "hst/motion_obj.h"

extern void FUN_0005ff00(void *obj, float value);

/* Pass value to the linked object and optionally remember it. */
void FUN_00132cd8(MotionObj *self,int value,int remember)
{
  if (self->unk50 != 0) {
    FUN_0005ff00(self->unk50, (float)value);
    if (remember != 0) {
      self->unk198 = value;
    }
  }
}
