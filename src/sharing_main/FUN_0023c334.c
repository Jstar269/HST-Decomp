/* HSTMATCH module=hstp_trans_main.prx start=0x0023c334 end=0x0023c34c symbol=FUN_0023c334 lang=c99 */
/* Clone of src/eboot/FUN_0022c860.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

u8 FUN_0023c334(void)
{
  return DAT_003ea8e8->unke04f;
}
