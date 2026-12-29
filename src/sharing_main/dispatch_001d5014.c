/* HSTMATCH module=hstp_trans_main.prx start=0x001d5014 end=0x001d50d4 symbol=FUN_001d5014 lang=c99 */
/* Clone of src/eboot/dispatch_001c6bec.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: used a direct nonnegative signed guard; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/gimmick_mgr.h"

extern void FUN_001d08d8();
extern void FUN_001d0a3c();
extern void FUN_0023ba04();

enum { ID_LIMIT = 0x11 };

/* Forwards a request with id below ID_LIMIT to the manager's state (two helper variants depending on variant < 0), then resets unk154. */
void FUN_001d5014(GimmickMgr *self,int id,u32 value,int variant,u32 arg4, u32 arg5)
{
  if (id < ID_LIMIT) {
    if (id >= 0) {
      FUN_0023ba04(id,value);
    }
    if (variant < 0) {
      FUN_001d08d8(self->state,id,value,arg4,arg5);
    }
    else {
      FUN_001d0a3c(self->state,variant,id,value,arg4,arg5);
    }
    self->unk154 = -1;
  }
}
