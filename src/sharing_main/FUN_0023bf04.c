/* HSTMATCH module=hstp_trans_main.prx start=0x0023bf04 end=0x0023bf2c symbol=FUN_0023bf04 lang=c99 */
/* Clone of src/eboot/FUN_0022c484.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

/* Length of the losing streak, 0 while there is none. */
int FUN_0023bf04(void)
{
  if (DAT_003ea8e8->streak < 0) {
    return -DAT_003ea8e8->streak;
  }
  return 0;
}
