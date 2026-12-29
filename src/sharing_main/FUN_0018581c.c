/* HSTMATCH module=hstp_trans_main.prx start=0x0018581c end=0x00185834 symbol=FUN_0018581c lang=c99 */
/* Clone of src/eboot/FUN_00179190.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the host object comes from its shared header; the member is an array of pointers; exact match verified; names and types await human review. */
#include "hst/list_host.h"

/* First word of a record of the first list. */
int FUN_0018581c(ListHost *host, int index)
{
  return *((int **)host->list1a.data)[index];
}
