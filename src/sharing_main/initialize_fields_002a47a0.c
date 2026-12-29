/* HSTMATCH module=hstp_trans_main.prx start=0x002a47a0 end=0x002a47fc symbol=FUN_002a47a0 lang=c99 */
/* Clone of src/eboot/initialize_fields_00293194.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed object and float parameters and an unsigned flag; readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/ctl_obj.h"

extern int DAT_003daec4;
extern void FUN_000648f4();

/* Resets the control object with level CTL_LEVEL_MAX and the given start value. */
void FUN_002a47a0(CtlObj *ctl,float start)
{
  ctl->unk40 = 0;
  ctl->unk4 = 30.0f;
  ctl->unk8 = 30.0f;
  ctl->level = 0.0f;
  ctl->level = CTL_LEVEL_MAX;
  ctl->unk4c = 0;
  ctl->active = 0;
  ctl->start = start;
  ctl->unk54 = 0;
  if (ctl->mode == 0) {
    FUN_000648f4(DAT_003daec4,0xf);
  }
}
