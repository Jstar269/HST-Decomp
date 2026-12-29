/* HSTMATCH module=EBOOT.BIN start=0x0022cc54 end=0x0022cc64 symbol=FUN_0022cc54 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared save-file type; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

/* The first word of the setup table. */
int FUN_0022cc54(void)
{
  return DAT_003415a8->table[0];
}
