/* HSTMATCH module=EBOOT.BIN start=0x0022c4ac end=0x0022c4d8 symbol=FUN_0022c4ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the members come from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

void FUN_0022c4ac(int first, int second)
{
  DAT_003415a8->unke020 = first;
  DAT_003415a8->unke024 = second;
}
