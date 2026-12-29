/* HSTMATCH module=EBOOT.BIN start=0x0022c0d4 end=0x0022c0f4 symbol=FUN_0022c0d4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

bool FUN_0022c0d4(void)
{
  return (DAT_003415a8->flags & SAVE_FLAG_PLAYING) != 0;
}
