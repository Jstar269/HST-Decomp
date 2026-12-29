/* HSTMATCH module=hstp_trans_main.prx start=0x0001c090 end=0x0001c134 symbol=FUN_0001c090 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: positive-path guard, retained intermediate pointer store, and byte-offset expression; corrected by an AI agent (Claude Code, claude-opus-5-6): the archive and its entries are types of hst/archive.h, the name is a parameter again and the index is a local of its own; exact match verified; names and types await human review. */
#include "hst/archive.h"
#include "hst/types.h"

extern int FUN_0001bd34(Archive *self, const char *name);

/* Opens a file of the archive: its size, its kind and the place where its data starts. */
bool FUN_0001c090(Archive *self, const char *name)
{
  int index = FUN_0001bd34(self, name);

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
