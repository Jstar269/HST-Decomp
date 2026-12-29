/* HSTMATCH module=EBOOT.BIN start=0x0001c560 end=0x0001c604 symbol=FUN_0001c560 lang=c99 */
/* Clone of src/sharing_main/FUN_0001c090.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the archive and its entries are types of hst/archive.h, the name is a parameter again and the index is a local of its own; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: positive-path guard, retained intermediate pointer store, and u8-offset expression; exact match verified; names and types await human review. */
#include "hst/archive.h"
#include "hst/types.h"

extern int FUN_0001c204(Archive *self, const char *name);

/* Opens a file of the archive: its size, its kind and the place where its data starts. */
bool FUN_0001c560(Archive *self, const char *name)
{
  int index = FUN_0001c204(self, name);

  if (index >= 0) {
    if (index < self->count) {
      const ArchiveEntry *entry = &self->data->entries[index];
      self->cursor = &entry->size;
      self->cursor++;
      self->fileSize = entry->size;
      self->fileKind = *self->cursor;
      self->cursor = (const unsigned int *)self->data + (self->fileKind & 0xfffffff);
      self->fileKind >>= 28;
      return true;
    }
  }
  self->cursor = 0;
  self->fileSize = 0;
  return false;
}
