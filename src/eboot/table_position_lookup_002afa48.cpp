/* HSTMATCH module=EBOOT.BIN start=0x002afa48 end=0x002afaf8 symbol=FUN_002afa48 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the table cursor and comparison, preserved the fixed-point value types, and reversed the zero-flag arm; corrected by an AI agent (Claude Code, claude-opus-5-6): the table and its records are the shared type of the 0x2afaf8 source; exact match verified; names and types await human review. */
#include "hst/kind_table.h"

extern "C" KindTable *DAT_0034b5d4;

/* Finds the last record at or before the input position: gives its index, and how far the input is on the way to the next
   record (1 past the last one). */
extern "C" void FUN_002afa48(int *out_index, float *out_value, int input)
{
  if (DAT_0034b5d4 == 0) return;
  if (out_index != 0) *out_index = 0;
  if (out_value != 0) *out_value = 0.0f;
  KindRecord *rec = &DAT_0034b5d4->rec[KIND_TABLE_COUNT - 1];
  for (int i = KIND_TABLE_COUNT - 1; i >= 0; i--, rec--) {
    int pos = rec->pos;
    if (input >= pos) {
      if (out_index != 0) *out_index = i;
      if (out_value == 0) return;
      if (i == KIND_TABLE_COUNT - 1) {
        *out_value = 1.0f;
        return;
      }
      *out_value = (float)(input - pos) / (float)(rec[1].pos - pos);
      return;
    }
  }
}
