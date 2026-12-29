/* HSTMATCH module=hstp_trans_main.prx start=0x001cf6dc end=0x001cf72c symbol=FUN_001cf6dc lang=c99 */
/* Clone of src/eboot/FUN_001c14c8.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a); corrected by an AI agent (Claude Code, claude-opus-5-6): the byte pairs cleared by index, opt_unroll_loops off; exact match verified; names and types await human review. */
#pragma opt_unroll_loops off
#include "hst/record_table.h"

extern void FUN_001ccd50();
extern void FUN_001cf558();

/* Reset the base part, refill the records and clear the byte pairs. */
void FUN_001cf6dc(RecordTable *self)
{
  int i;

  FUN_001ccd50(self->handle);
  self->unk410 = 0;
  FUN_001cf558(self);
  for (i = 0; i < 2; i++) {
    self->pair[i][0] = 0;
    self->pair[i][1] = 0;
  }
}
