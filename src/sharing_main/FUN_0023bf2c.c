/* HSTMATCH module=hstp_trans_main.prx start=0x0023bf2c end=0x0023bf58 symbol=FUN_0023bf2c lang=c99 */
/* Clone of src/eboot/FUN_0022c4ac.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the members come from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

void FUN_0023bf2c(int first, int second)
{
  DAT_003ea8e8->unke020 = first;
  DAT_003ea8e8->unke024 = second;
}
