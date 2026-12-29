/* HSTMATCH module=EBOOT.BIN start=0x0010b368 end=0x0010b3cc symbol=FUN_0010b368 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p1) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the key words cleared as an array; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_list.h"

#pragma opt_unroll_loops off

/* Reset the cursor state; unless keep_position is set, also go back to the start record. */
void FUN_0010b368(ModeList *self,int keep_position)
{
  u32 i;
  
  self->unkd0 = 0;
  if (keep_position == 0) {
    self->cur = self->start;
    self->unke0 = 0;
    self->last = self->rec_count + -1;
  }
  self->unke8 = 0;
  self->unke9 = 0;
  self->unkea = 0;
  self->unkec = 0;
  self->unkee = 0;
  self->unk11c = 0;
  self->unk11e = 0;
  for (i = 0; i < MODE_LIST_KEY_WORDS; i++)
    self->keys[i] = 0;
  self->unk12c = 1;
}
