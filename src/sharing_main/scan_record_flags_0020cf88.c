/* HSTMATCH module=hstp_trans_main.prx start=0x0020cf88 end=0x0020d018 symbol=FUN_0020cf88 lang=c99 */
/* Clone of src/eboot/scan_record_flags_001fe7b8.c (hstclone.py tag u5cr3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed records, two loops by index; exact match verified; names and types await human review. */
#include "hst/types.h"

#define NO_RECORD 0x7fffffff
typedef struct {
  int id;
  u8 flag;
  char pad05[0x20 - 5];
} Record;

/* Clears the flag of ten records; when one was set, sets it in the last record in use. */
void FUN_0020cf88(Record *records)
{
  bool found = false;

  for (int i = 0; i < 10; i++) {
    if (records[i].id != NO_RECORD && records[i].flag != 0)
      found = true;
    records[i].flag = 0;
  }
  if (found) {
    for (int i = 9; i >= 0; i--) {
      if (records[i].id != NO_RECORD) {
        records[i].flag = 1;
        return;
      }
    }
  }
}
