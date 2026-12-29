/* HSTMATCH module=EBOOT.BIN start=0x0022cbec end=0x0022cc04 symbol=FUN_0022cbec lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

int FUN_0022cbec(void)
{
  return DAT_003415a8->unkd4dc;
}
