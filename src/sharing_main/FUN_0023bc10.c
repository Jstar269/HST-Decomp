/* HSTMATCH module=hstp_trans_main.prx start=0x0023bc10 end=0x0023bc30 symbol=FUN_0023bc10 lang=c99 */
/* Clone of src/eboot/FUN_0022c15c.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

bool FUN_0023bc10(void)
{
  return (DAT_003ea8e8->flags & SAVE_FLAG_UNK2) != 0;
}
