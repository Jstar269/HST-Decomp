/* HSTMATCH module=hstp_trans_main.prx start=0x002637c0 end=0x00263808 symbol=FUN_002637c0 lang=c99 */
/* Clone of src/eboot/FUN_0025346c_0025346c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reversed the nested mode and byte arms and made the byte unsigned; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/sel_obj.h"

extern int FUN_001e7db4(char *, int);

/* Refreshes the handle: mode 0 when `enable` is 0, otherwise 2 if unk34 is set and 1 if not. */
void FUN_002637c0(SelObj *obj,int enable)
{
  u32 mode;
  
  if (enable != 0) {
    if (obj->unk34 != 0) {
      mode = 2;
    }
    else {
      mode = 1;
    }
  }
  else {
    mode = 0;
  }
  mode = FUN_001e7db4(obj->sub3c,mode);
  obj->handle = mode;
}
