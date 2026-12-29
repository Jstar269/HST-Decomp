/* HSTMATCH module=EBOOT.BIN start=0x00057034 end=0x0005708c symbol=FUN_00057034 lang=c99 */
/* Clone of src/sharing_main/reinit_member_00057c88.c (hstclone.py tag u3r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the model comes from its shared header, the name table has a type, and the needless casts are gone; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: restored param_1 passed to FUN_0005734c and simplified object allocation; exact match verified; names and types await human review. */

#include "hst/model.h"

extern void *FUN_00000bcc(int size);
extern struct NameTable *FUN_00056198(void *memory, void *names);
extern void FUN_0005708c(SkinModel *self);
extern void FUN_0005734c(SkinModel *self);

/* Uses a table that belongs to somebody else and builds the scales of the bones again. */
void FUN_00057034(SkinModel *self, void *names)
{
  struct NameTable *table;

  FUN_0005734c(self);
  table = FUN_00000bcc(16);
  if (table) {
    table = FUN_00056198(table, names);
  }
  self->names = table;
  FUN_0005708c(self);
}
