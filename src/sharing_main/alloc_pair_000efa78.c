/* HSTMATCH module=hstp_trans_main.prx start=0x000efa78 end=0x000efafc symbol=FUN_000efa78 lang=c99 */
/* Clone of src/eboot/alloc_pair_000ea868.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v0) corrected by an AI agent: merged each allocation store and restored the final constructor argument; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/pair_owner.h"

#define CHILD_SIZE 0x70 /* bytes allocated for each child */

extern int FUN_00000bcc();
extern u32 * FUN_0005b814(u32 *, int, int, int, int, int);

/* Allocate and construct the two children (identical arguments) and store them in the owner. */
void FUN_000efa78(PairOwner *self)
{
  u32 *obj;
  
  obj = (u32 *)FUN_00000bcc(CHILD_SIZE);
  if (obj != (u32 *)0x0)
    obj = FUN_0005b814(obj,1,4,1,1,0);
  self->first = obj;
  obj = (u32 *)FUN_00000bcc(CHILD_SIZE);
  if (obj != (u32 *)0x0)
    obj = FUN_0005b814(obj,1,4,1,1,0);
  self->second = obj;
}
