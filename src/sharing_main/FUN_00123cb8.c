/* HSTMATCH module=hstp_trans_main.prx start=0x00123cb8 end=0x00123d20 symbol=FUN_00123cb8 lang=c99 */
/* Clone of src/eboot/FUN_00118ae4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent: readability pass (names, structs, constants), earlier refined by hstperm.py random mutation (perm-p1/r00/f0276_00123cb8_m00.c); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/deque_owner.h"

extern int FUN_001235a0();
extern u32 FUN_00123d20();
extern u32 * FUN_00123e9c();
extern u32 FUN_00123eb4();

/* Container base constructor taking an allocator: copies via a temporary, then zeroes the two tail words. */
DequeBox * FUN_00123cb8(DequeBox *self,u32 other)
{
  u32 alloc;
  u8 allocTmp [4];
  u8 temp [16];
  
  alloc = FUN_00123eb4(allocTmp);
  FUN_00123e9c(temp,alloc);
  FUN_00123d20(self,other,temp);
  FUN_001235a0(temp,0xffffffff);
  self->unk10 = 0;
  self->unk14 = 0;
  return self;
}
