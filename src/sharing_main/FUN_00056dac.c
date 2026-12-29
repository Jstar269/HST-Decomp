/* HSTMATCH module=hstp_trans_main.prx start=0x00056dac end=0x00056de8 symbol=FUN_00056dac lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): set the resource pointer and ownership flag; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern void FUN_00056ecc();

ResourceRef *FUN_00056dac(ResourceRef *self,u32 *data)
{
  FUN_00056ecc(self);
  self->data = data;
  self->owned = 0;
  return self;
}
