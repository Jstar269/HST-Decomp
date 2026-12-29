/* HSTMATCH module=hstp_trans_main.prx start=0x00185884 end=0x0018589c symbol=FUN_00185884 lang=c99 */
/* Clone of src/eboot/FUN_001791f8.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the host object comes from its shared header; the member is an array of pointers; exact match verified; names and types await human review. */
#include "hst/list_host.h"

/* First word of a record of the second list. */
int FUN_00185884(ListHost *host, int index)
{
  return *((int **)host->list2a.data)[index];
}
