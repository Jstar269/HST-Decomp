/* HSTMATCH module=hstp_trans_main.prx start=0x001f3c0c end=0x001f3c4c symbol=FUN_001f3c0c lang=c99 */
/* Clone of src/eboot/member_callback_after_lookup_001e59f4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed FUN_001f08e8 as receiver-only; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/result_scene.h"

extern void FUN_001f08e8(ResultScene *);
extern void FUN_0023212c();

/* Free the owned objects, then pass the part at 0x1954 and the value to the callback with flag 1. */
void FUN_001f3c0c(ResultScene *self,u32 arg)
{
  FUN_001f08e8(self);
  FUN_0023212c(self->part1954,arg,1);
}
