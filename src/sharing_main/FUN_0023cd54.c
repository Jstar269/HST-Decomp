/* HSTMATCH module=hstp_trans_main.prx start=0x0023cd54 end=0x0023cd64 symbol=FUN_0023cd54 lang=c99 */
/* Clone of src/eboot/FUN_0022cc54.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared save-file type; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

/* The first word of the setup table. */
int FUN_0023cd54(void)
{
  return DAT_003ea8e8->table[0];
}
