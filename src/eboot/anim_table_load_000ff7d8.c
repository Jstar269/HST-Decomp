/* HSTMATCH module=EBOOT.BIN start=0x000ff7d8 end=0x000ff98c symbol=FUN_000ff7d8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s512a) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): rows of four halfwords and names of fixed length, both indexed; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/table_reader.h"

#define ANIM_ROW_SIZE 8     /* four halfwords per row */
#define ANIM_NAME_SIZE 0x80 /* bytes per row name */

/* Table loaded from a file: row count (including the header row), the rows of four halfwords and optionally the row names. */
typedef struct AnimTable {
  int count;    /* 0x00 */
  u16 (*rows)[4];   /* 0x04 */
  char (*names)[ANIM_NAME_SIZE];  /* 0x08 */
} AnimTable;

extern unsigned char DAT_0033a6dc;
extern void *FUN_00000a90();
extern u32 * FUN_000149a8();
extern int * FUN_000649c0();
extern int * FUN_00064a08();
extern u32 FUN_00064bf4();
extern u32 FUN_000650e0();
extern int FUN_00065104();
extern int FUN_0006517c();

/* Opens the table file and loads its rows (and the names too when DAT_0033a6dc is set). Returns 1 on success, 0 if it cannot be opened. */
u32 FUN_000ff7d8(AnimTable *table,u32 path,u32 arg3,u32 arg4)
{
  u8 opened;
  u16 value;
  int n;
  u32 result;
  TableReader reader;

  FUN_000649c0(&reader);
  opened = FUN_00064bf4(&reader,path,arg3,arg4);
  if (opened == '\0') {
    table->count = 0;
    FUN_00064a08(&reader,0xffffffff);
    result = 0;
  }
  else {
    n = FUN_000650e0(&reader);
    table->count = n;
    table->rows = FUN_00000a90((n - 1) * sizeof(*table->rows));
    for (int row = 0; row < table->count - 1; row++) {
      value = FUN_00065104(&reader,row + 1,1);
      table->rows[row][0] = value;
      value = FUN_00065104(&reader,row + 1,2);
      table->rows[row][1] = value;
      value = FUN_00065104(&reader,row + 1,3);
      table->rows[row][2] = value;
      value = FUN_00065104(&reader,row + 1,4);
      table->rows[row][3] = value;
    }
    if (DAT_0033a6dc != 0) {
      table->names = FUN_00000a90((table->count - 1) * ANIM_NAME_SIZE);
      for (int i = 0; i < table->count - 1; i++) {
        result = FUN_0006517c(&reader,i + 1,0);
        FUN_000149a8(table->names[i],result);
      }
    }
    FUN_00064a08(&reader,0xffffffff);
    result = 1;
  }
  return result;
}
