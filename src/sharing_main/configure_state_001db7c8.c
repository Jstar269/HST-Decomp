/* HSTMATCH module=hstp_trans_main.prx start=0x001db7c8 end=0x001db840 symbol=FUN_001db7c8 lang=c99 */
/* Clone of src/eboot/configure_state_001cd060.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: used a signed status test and passed the third helper argument through the byte store; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/flow_state.h"

enum {
  FLOW_STATE_A = 7,
  FLOW_STATE_B = 0xb
};

extern int DAT_003f48d0;
extern void FUN_001d06dc();
extern void FUN_001dbf68();
extern void FUN_002bd0f4();

/* Enter state A (clearing two fields first) when DAT_003f48d0 is positive, else state B. */
void FUN_001db7c8(FlowOwner *self)
{
  u32 state_ptr;
  FlowState *state;
  
  FUN_002bd0f4();
  if (DAT_003f48d0 > 0) {
    state = self->state;
    state->unke0 = 0;
    state->unke4 = 1;
    FUN_001dbf68(state,FLOW_STATE_A,1);
    FUN_001d06dc(state);
  }
  else {
    state_ptr = (u32)self->state;
    FUN_001dbf68(state_ptr,FLOW_STATE_B,1);
    FUN_001d06dc(state_ptr);
  }
  return;
}
