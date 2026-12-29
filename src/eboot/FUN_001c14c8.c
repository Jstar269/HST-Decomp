/* HSTMATCH module=EBOOT.BIN start=0x001c14c8 end=0x001c1518 symbol=FUN_001c14c8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a); corrected by an AI agent (Claude Code, claude-opus-5-6): the byte pairs cleared by index, opt_unroll_loops off; exact match verified; names and types await human review. */
#pragma opt_unroll_loops off
#include "hst/record_table.h"

extern void FUN_001beffc();
extern void FUN_001c1344();

/* Reset the base part, refill the records and clear the byte pairs. */
void FUN_001c14c8(RecordTable *self)
{
  int i;

  FUN_001beffc(self->handle);
  self->unk410 = 0;
  FUN_001c1344(self);
  for (i = 0; i < 2; i++) {
    self->pair[i][0] = 0;
    self->pair[i][1] = 0;
  }
}
