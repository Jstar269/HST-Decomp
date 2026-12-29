/* HSTMATCH module=hstp_trans_main.prx start=0x001db84c end=0x001db8a4 symbol=FUN_001db84c lang=c99 */
/* Clone of src/eboot/allocate_indexed_copy_001cd0e4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: reused the allocation result for the conditional copy and return; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

#define COPY_OBJECT_SIZE 0x100 /* size of the allocated copy */

extern int FUN_00000bcc();
extern u32 * FUN_0029b9cc();

/* Allocate a copy of the object at table[index]; returns 0 when the slot is empty. */
u32 FUN_001db84c(FlowOwner *self,int index)
{
  int source = self->table[index];
  int result;

  if (source == 0) return 0;
  result = FUN_00000bcc(COPY_OBJECT_SIZE);
  if (result != 0) result = (int)FUN_0029b9cc((int *)result,source);
  return (u32)result;
}
