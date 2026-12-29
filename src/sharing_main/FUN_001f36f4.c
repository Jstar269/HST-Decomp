/* HSTMATCH module=hstp_trans_main.prx start=0x001f36f4 end=0x001f373c symbol=FUN_001f36f4 lang=c99 */
/* Clone of src/eboot/FUN_001e54dc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the first call's receiver argument and the member load at +0x175c; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/result_scene.h"

extern void FUN_00108f54();
extern void FUN_001f08e8();
extern void FUN_001f373c();

/* Free the owned objects and the part at 0x175c, then continue with the caller's value. */
void FUN_001f36f4(ResultScene *self,u32 arg)
{
  FUN_001f08e8(self);
  FUN_00108f54(self->part175c,0);
  FUN_001f373c(self,arg);
}
