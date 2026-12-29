/* HSTMATCH module=EBOOT.BIN start=0x000655f8 end=0x0006569c symbol=FUN_000655f8 lang=c++ */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): typed table (hst/table_reader.h); the names are looked up with the find() and the iterator of the map; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/table_reader.h"

/* Virtual function 2 of the cell in row `row` and the column of that name; 0 when there is none. */
extern "C" float FUN_000655f8(LookupTable *self, int row, const char *column)
{
  int i = LookupTable::IndexOf(self->columnNames, column);
  if (row >= 0 && i >= 0)
    return self->rows[row].items[i]->vfn2();
  return 0.0f;
}
