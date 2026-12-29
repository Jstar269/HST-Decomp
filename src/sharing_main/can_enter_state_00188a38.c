/* HSTMATCH module=hstp_trans_main.prx start=0x00188a38 end=0x00188a90 symbol=FUN_00188a38 lang=c99 */
/* Clone of src/eboot/can_enter_state_0017c344.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: corrected the helper return type and short-circuit returns; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/pending_slots.h"

extern u32 FUN_0020d018();
extern int FUN_0020d144();

/* Returns 1 when both checks (copy slot, then current slot) return 0 for the state. */
int FUN_00188a38(PendingSlotsObj *self)
{
  int rejected;
  
  rejected = FUN_0020d144(&self->copy,self->state);
  if (rejected == 0) {
    rejected = FUN_0020d018(&self->current,self->state,0);
    if (rejected == 0) return 1;
  }
  return 0;
}
