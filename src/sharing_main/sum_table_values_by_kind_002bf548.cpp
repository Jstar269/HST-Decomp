/* HSTMATCH module=hstp_trans_main.prx start=0x002bf548 end=0x002bf5d0 symbol=FUN_002bf548 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the table type is in a shared header; exact match verified; names and types await human review. */
#include "hst/kind_table.h"

extern "C" KindTable *DAT_003f4914;

/* Adds up the values of the records with index <= n by kind. */
extern "C" void FUN_002bf548(float *out, int n)
{
  for (int k = 0; k < 5; k++) out[k] = 0.0f;
  for (int i = 0; i < KIND_TABLE_COUNT; i++) {
    if (n >= i) {
      KindRecord *r = DAT_003f4914->Get(i);
      out[r->kind] += r->value;
    }
  }
}
