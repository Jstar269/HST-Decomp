/* HSTMATCH module=EBOOT.BIN start=0x0022c1ac end=0x0022c1c4 symbol=FUN_0022c1ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

void FUN_0022c1ac(int value)
{
  DAT_003415a8->unkd4d4 = value;
}
