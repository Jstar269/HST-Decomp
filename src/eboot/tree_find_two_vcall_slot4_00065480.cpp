/* HSTMATCH module=EBOOT.BIN start=0x00065480 end=0x00065554 symbol=FUN_00065480 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane dsn2, DeepSeek V4.1 Flash (Freebuff)); corrected by an AI agent (Codex, gpt-6.3-astra); corrected by an AI agent (Claude Code, claude-opus-5-6): the names are looked up with the find() and the iterator of the map; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/table_reader.h"

/* Number in the cell of the row and the column with these names; 0 when there is none. */
extern "C" float FUN_00065480(LookupTable *self, const char *row, const char *column)
{
  int r = LookupTable::IndexOf(self->rowNames, row);
  int c = LookupTable::IndexOf(self->columnNames, column);
  if (r >= 0 && c >= 0)
    return self->rows[r].items[c]->vfn2();
  return 0.0f;
}
