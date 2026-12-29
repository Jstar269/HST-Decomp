/* HSTMATCH module=EBOOT.BIN start=0x0006569c end=0x00065740 symbol=FUN_0006569c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane dsn2, DeepSeek V4.1 Flash (Freebuff)); corrected by an AI agent (Codex, gpt-6.3-astra); corrected by an AI agent (Claude Code, claude-opus-5-6): the names are looked up with the find() and the iterator of the map; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/table_reader.h"

/* Virtual function 3 of the cell in row `row` and the column of that name; 0 when there is none. */
extern "C" int FUN_0006569c(LookupTable *self, int row, const char *column)
{
  int i = LookupTable::IndexOf(self->columnNames, column);
  if (row >= 0 && i >= 0)
    return self->rows[row].items[i]->vfn3();
  return 0;
}
