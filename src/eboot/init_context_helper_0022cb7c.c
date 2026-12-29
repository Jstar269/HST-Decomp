/* HSTMATCH module=EBOOT.BIN start=0x0022cb7c end=0x0022cbd4 symbol=FUN_0022cb7c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: nested if checks with shared final return 0; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): pointer types in place of int; exact match verified; names and types await human review. */
#include "hst/save_file.h"

struct RecordVec;

struct System {
    char pad000[0x17c];
    struct RecordVec *records; /* 0x17c */
};

extern SaveFile *DAT_003415a8;
extern struct System *DAT_0034a114;
extern int FUN_0028c4c0(struct RecordVec *records, int *table);

/* Checks the records of the system object against a table; null selects the setup table of the save data. */
int FUN_0022cb7c(int *table)
{
  if (DAT_0034a114) {
    struct RecordVec *records = DAT_0034a114->records;
    if (records) {
      if (!table) {
        table = DAT_003415a8->table;
      }
      return FUN_0028c4c0(records, table);
    }
  }
  return 0;
}
