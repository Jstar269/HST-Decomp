/* HSTMATCH module=hstp_trans_main.prx start=0x00057c88 end=0x00057ce0 symbol=FUN_00057c88 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: restored param_1 passed to FUN_00057fa0 and simplified object allocation; corrected by an AI agent (Claude Code, claude-opus-5-6): the model comes from its shared header, the name table has a type, and the needless casts are gone; exact match verified; names and types await human review. */

#include "hst/model.h"

extern void *FUN_00000bcc(int size);
extern struct NameTable *FUN_00056dac(void *memory, void *names);
extern void FUN_00057ce0(SkinModel *self);
extern void FUN_00057fa0(SkinModel *self);

/* Uses a table that belongs to somebody else and builds the scales of the bones again. */
void FUN_00057c88(SkinModel *self, void *names)
{
  struct NameTable *table;

  FUN_00057fa0(self);
  table = FUN_00000bcc(16);
  if (table) {
    table = FUN_00056dac(table, names);
  }
  self->names = table;
  FUN_00057ce0(self);
}
