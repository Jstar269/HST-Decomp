/* HSTMATCH module=hstp_trans_main.prx start=0x00105070 end=0x00105224 symbol=FUN_00105070 lang=c99 */
/* Clone of src/eboot/anim_table_load_000ff7d8.c (hstclone.py tag c43): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): rows of four halfwords and names of fixed length, both indexed; exact match verified; names and types await human review. */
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

extern unsigned char DAT_003e3a1c;
extern void *FUN_00000a90();
extern u32 * FUN_000149a8();
extern int * FUN_00065884();
extern int * FUN_000658cc();
extern u32 FUN_00065ab8();
extern u32 FUN_00065fa4();
extern int FUN_00066038();
extern int FUN_000661a8();

/* Opens the table file and loads its rows (and the names too when DAT_003e3a1c is set). Returns 1 on success, 0 if it cannot be opened. */
u32 FUN_00105070(AnimTable *table,u32 path,u32 arg3,u32 arg4)
{
  u8 opened;
  u16 value;
  int n;
  u32 result;
  TableReader reader;

  FUN_00065884(&reader);
  opened = FUN_00065ab8(&reader,path,arg3,arg4);
  if (opened == '\0') {
    table->count = 0;
    FUN_000658cc(&reader,0xffffffff);
    result = 0;
  }
  else {
    n = FUN_00065fa4(&reader);
    table->count = n;
    table->rows = FUN_00000a90((n - 1) * sizeof(*table->rows));
    for (int row = 0; row < table->count - 1; row++) {
      value = FUN_00066038(&reader,row + 1,1);
      table->rows[row][0] = value;
      value = FUN_00066038(&reader,row + 1,2);
      table->rows[row][1] = value;
      value = FUN_00066038(&reader,row + 1,3);
      table->rows[row][2] = value;
      value = FUN_00066038(&reader,row + 1,4);
      table->rows[row][3] = value;
    }
    if (DAT_003e3a1c != 0) {
      table->names = FUN_00000a90((table->count - 1) * ANIM_NAME_SIZE);
      for (int i = 0; i < table->count - 1; i++) {
        result = FUN_000661a8(&reader,i + 1,0);
        FUN_000149a8(table->names[i],result);
      }
    }
    FUN_000658cc(&reader,0xffffffff);
    result = 1;
  }
  return result;
}
