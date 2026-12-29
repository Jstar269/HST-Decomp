/* HSTMATCH module=EBOOT.BIN start=0x001791f8 end=0x00179210 symbol=FUN_001791f8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the host object comes from its shared header; the member is an array of pointers; exact match verified; names and types await human review. */
#include "hst/list_host.h"

/* First word of a record of the second list. */
int FUN_001791f8(ListHost *host, int index)
{
  return *((int **)host->list2a.data)[index];
}
