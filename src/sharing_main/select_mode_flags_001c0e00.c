/* HSTMATCH module=hstp_trans_main.prx start=0x001c0e00 end=0x001c0eb8 symbol=FUN_001c0e00 lang=c99 */
/* Clone of src/eboot/select_mode_flags_001b2cd0.c (hstclone.py tag c20s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with its shared types; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: matched the status return type and branch polarity; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_table.h"

extern void FUN_001be964();
extern int FUN_0023c5e0();

/* Load slot 1 (with the caller's argument), pick slot 0xaf or 0xae by a mode query and make it the current state, then load slots 0x3e and 0x53. */
void FUN_001c0e00(SlotTable **ref,u32 arg)
{
  SlotTable *table;
  
  table = *ref;
  FUN_001be964(table,1,0,arg,0);
  if (FUN_0023c5e0(8) != 0) {
    FUN_001be964(table,0xaf,0,0,0);
    table->cur = 0xaf;
  }
  else {
    FUN_001be964(table,0xae,0,0,0);
    table->cur = 0xae;
  }
  FUN_001be964(table,0x3e,0,0,0);
  FUN_001be964(table,0x53,0,0,0);
}
