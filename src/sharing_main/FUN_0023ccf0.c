/* HSTMATCH module=hstp_trans_main.prx start=0x0023ccf0 end=0x0023cd08 symbol=FUN_0023ccf0 lang=c99 */
/* Clone of src/eboot/FUN_0022cbec.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

int FUN_0023ccf0(void)
{
  return DAT_003ea8e8->unkd4dc;
}
