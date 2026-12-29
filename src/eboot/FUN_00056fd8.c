/* HSTMATCH module=EBOOT.BIN start=0x00056fd8 end=0x00057034 symbol=FUN_00056fd8 lang=c99 */
/* Clone of src/sharing_main/FUN_00057c2c.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the model comes from its shared header, the name table has a type, the unused local and the casts are gone; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent: typed the initialization helper receiver, retained its result through the nonnull guard, and used one shared field store; exact match verified; names and types await human review. */

#include "hst/model.h"

extern void *FUN_00000bcc(int size);
extern struct NameTable *FUN_00056110(void *memory, void *file, int size);
extern void FUN_0005708c(SkinModel *self);
extern void FUN_0005734c(SkinModel *self);

/* Makes a table of its own from a file and builds the scales of the bones again. */
void FUN_00056fd8(SkinModel *self, void *file)
{
  struct NameTable *table;

  FUN_0005734c(self);
  table = FUN_00000bcc(16);
  if (table) {
    table = FUN_00056110(table, file, 0);
  }
  self->names = table;
  FUN_0005708c(self);
}
