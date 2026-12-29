/* HSTMATCH module=hstp_trans_main.prx start=0x00057c2c end=0x00057c88 symbol=FUN_00057c2c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent: typed the initialization helper receiver, retained its result through the nonnull guard, and used one shared field store; corrected by an AI agent (Claude Code, claude-opus-5-6): the model comes from its shared header, the name table has a type, the unused local and the casts are gone; exact match verified; names and types await human review. */

#include "hst/model.h"

extern void *FUN_00000bcc(int size);
extern struct NameTable *FUN_00056d24(void *memory, void *file, int size);
extern void FUN_00057ce0(SkinModel *self);
extern void FUN_00057fa0(SkinModel *self);

/* Makes a table of its own from a file and builds the scales of the bones again. */
void FUN_00057c2c(SkinModel *self, void *file)
{
  struct NameTable *table;

  FUN_00057fa0(self);
  table = FUN_00000bcc(16);
  if (table) {
    table = FUN_00056d24(table, file, 0);
  }
  self->names = table;
  FUN_00057ce0(self);
}
