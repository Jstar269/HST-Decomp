/* HSTMATCH module=hstp_trans_main.prx start=0x00227150 end=0x00227284 symbol=FUN_00227150 lang=c99 */
/* Reconstruction by an AI agent: port of dispatch_effect_by_kind_002180a8.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern char DAT_002d0154[], DAT_002d012c[], DAT_002d011c[];
extern void FUN_002264bc(const char *, ...);

#include "hst/row_tables.h"

extern RowTables *DAT_003ea848;
extern int FUN_001711f4(void *, int);
extern float FUN_00170b24(RowEntry *, int);
extern float FUN_00170bc4(RowEntry *, int);
extern float FUN_00170c70(RowEntry *, int);
extern float FUN_00170db0(RowEntry *, int);
extern float FUN_00170d10(RowEntry *, int);

float FUN_00227150(int unused, int table_index, int row_key, int kind, int arg)
{
  int row_index;
  RowEntry *row;
  RowTable *table;
  float result;

  row_index = FUN_001711f4(&DAT_003ea848->tables[table_index], row_key);
  table = DAT_003ea848->tables + table_index;
  if (row_index < 0 || (unsigned)row_index >= table->count) {
      FUN_002264bc(DAT_002d0154, DAT_002d012c, DAT_002d011c, 236);
      for (;;) {}
  }
  row = table->rows + row_index;
  result = 0.0f;
  switch (kind) {
  case 0:
    result = FUN_00170b24(row, arg);
    break;
  case 1:
    result = FUN_00170bc4(row, arg);
    break;
  case 2:
    result = FUN_00170c70(row, arg);
    break;
  case 3:
    result = FUN_00170db0(row, arg);
    break;
  case 4:
    result = FUN_00170d10(row, arg);
    break;
  }
  return result;
}
