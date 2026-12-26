/* HSTMATCH module=hstp_trans_main.prx start=0x00227284 end=0x002273b8 symbol=FUN_00227284 lang=c99 */
/* Reconstruction by an AI agent: port of dispatch_int_by_kind_002181a4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0154[];
extern const char DAT_002d012c[];
extern const char DAT_002d011c[];
extern void FUN_002264bc(const char *, ...);

#include "hst/row_tables.h"

struct CheckedRowTable { RowEntry *rows; unsigned count; char pad[16]; };
struct CheckedTables { struct CheckedRowTable tables[2]; };
extern struct CheckedTables *DAT_003ea848;
extern int FUN_001711f4(void *, int);
extern int FUN_00170e50(RowEntry *, int);
extern int FUN_00170ef0(RowEntry *, int);
extern int FUN_00171014(RowEntry *, int);
extern int FUN_00171154(RowEntry *, int);
extern int FUN_001710b4(RowEntry *, int);

int FUN_00227284(int unused, int table_index, int row_key, int kind, int arg)
{
  int row_index;
  RowEntry *row;
  int result;

  row_index = FUN_001711f4(&DAT_003ea848->tables[table_index], row_key);
  struct CheckedRowTable *table = &DAT_003ea848->tables[table_index];
  if (!(row_index >= 0 && (unsigned)row_index < table->count)) { FUN_002264bc(DAT_002d0154, DAT_002d012c, DAT_002d011c, 236); for (;;) {} }
  row = &table->rows[row_index];
  result = 0;
  switch (kind) {
  case 0:
    result = FUN_00170e50(row, arg);
    break;
  case 1:
    result = FUN_00170ef0(row, arg);
    break;
  case 2:
    result = FUN_00171014(row, arg);
    break;
  case 3:
    result = FUN_00171154(row, arg);
    break;
  case 4:
    result = FUN_001710b4(row, arg);
    break;
  }
  return result;
}
