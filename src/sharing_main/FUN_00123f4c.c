/* HSTMATCH module=hstp_trans_main.prx start=0x00123f4c end=0x00123fb4 symbol=FUN_00123f4c lang=c99 */
/* Clone of src/eboot/FUN_00118ae4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent: readability pass (names, structs, constants), earlier refined by hstperm.py random mutation (perm-p1/r00/f0276_00123f4c_m00.c); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/deque_owner.h"

extern int FUN_00123668();
extern u32 FUN_00123fb4();
extern u32 * FUN_00124130();
extern u32 FUN_00124148();

/* Container base constructor taking an allocator: copies via a temporary, then zeroes the two tail words. */
DequeBox * FUN_00123f4c(DequeBox *self,u32 other)
{
  u32 alloc;
  u8 allocTmp [4];
  u8 temp [16];
  
  alloc = FUN_00124148(allocTmp);
  FUN_00124130(temp,alloc);
  FUN_00123fb4(self,other,temp);
  FUN_00123668(temp,0xffffffff);
  self->unk10 = 0;
  self->unk14 = 0;
  return self;
}
