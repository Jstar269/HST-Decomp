/* HSTMATCH module=hstp_trans_main.prx start=0x0023cc80 end=0x0023ccd8 symbol=FUN_0023cc80 lang=c99 */
/* Clone of src/eboot/init_context_helper_0022cb7c.c (hstclone.py tag u6fr1s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): pointer types in place of int; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: nested if checks with shared final return 0; exact match verified; names and types await human review. */
#include "hst/save_file.h"

struct RecordVec;

struct System {
    char pad000[0x17c];
    struct RecordVec *records; /* 0x17c */
};

extern SaveFile *DAT_003ea8e8;
extern struct System *DAT_003f344c;
extern int FUN_0029dc88(struct RecordVec *records, int *table);

/* Checks the records of the system object against a table; null selects the setup table of the save data. */
int FUN_0023cc80(int *table)
{
  if (DAT_003f344c) {
    struct RecordVec *records = DAT_003f344c->records;
    if (records) {
      if (!table) {
        table = DAT_003ea8e8->table;
      }
      return FUN_0029dc88(records, table);
    }
  }
  return 0;
}
