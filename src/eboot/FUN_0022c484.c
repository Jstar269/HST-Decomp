/* HSTMATCH module=EBOOT.BIN start=0x0022c484 end=0x0022c4ac symbol=FUN_0022c484 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

/* Length of the losing streak, 0 while there is none. */
int FUN_0022c484(void)
{
  if (DAT_003415a8->streak < 0) {
    return -DAT_003415a8->streak;
  }
  return 0;
}
