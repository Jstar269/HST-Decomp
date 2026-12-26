/* HSTMATCH module=hstp_trans_main.prx start=0x00177d88 end=0x00177e58 symbol=FUN_00177d88 lang=c99 */
/* Reconstruction by an AI agent: port of table_row_get_0016bb98.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

#define ROW_TABLE_NPC 1   /* index of the table used for names that start with "Npc" */
#define ROW_TABLE_BASE 0

typedef struct Row {          /* size 0x22c */
  char pad00[0x14];
  signed char unk14;          /* 0x14 */
  char pad15[0x22c - 0x15];
} Row;

typedef struct RowTable {     /* size 0x18 */
  Row *rows;                  /* 0x00 */
  unsigned int count;         /* 0x04 */
  char pad08[0x10];
} RowTable;

typedef struct RowTables {
  RowTable tables[2];         /* base table, then the Npc table */
} RowTables;

extern RowTables *DAT_003ea848;
extern const char DAT_00387a84[];
extern const char DAT_002d011c[];
extern const char DAT_002d012c[];
extern const char DAT_002d0154[];
extern int FUN_00014d64(char *, const char *);
extern int FUN_001711f4(void *, char *);
extern void FUN_00177d5c(const char *, ...);

/* Looks up a row by name in the Npc table (names starting with "Npc") or the base table and returns its byte at +0x14. */
static inline Row *RowAt(RowTable *t, int i) { return &t->rows[i]; }

int FUN_00177d88(int unused, char *name)
{
  int idx;
  int kind;
  RowTable *tbl;

  if (FUN_00014d64(name, DAT_00387a84) != 0) {
    kind = ROW_TABLE_NPC;
    idx = FUN_001711f4(&DAT_003ea848->tables[ROW_TABLE_NPC], name);
  } else {
    kind = ROW_TABLE_BASE;
    idx = FUN_001711f4(DAT_003ea848, name);
  }
  tbl = &DAT_003ea848->tables[kind];
  if (!(0 <= idx && (unsigned int)idx < tbl->count)) {
    FUN_00177d5c(DAT_002d0154, DAT_002d012c, DAT_002d011c, 236);
    for (;;) {
    }
  }
  return RowAt(tbl, idx)->unk14;
}
