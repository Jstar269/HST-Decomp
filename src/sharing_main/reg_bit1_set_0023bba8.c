/* HSTMATCH module=hstp_trans_main.prx start=0x0023bba8 end=0x0023bc10 symbol=FUN_0023bba8 lang=c99 */
/* Reconstruction by an AI agent: clone of the source of reg_bit1_set_0022c0f4.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): one shared save-file type and plain flag updates in place of two views of the block; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

/* Sets or clears the second flag and stores the value that belongs to it. */
void FUN_0023bba8(int enable, u32 value)
{
  if (enable) {
    DAT_003ea8e8->flags |= SAVE_FLAG_UNK2;
  } else {
    DAT_003ea8e8->flags &= ~SAVE_FLAG_UNK2;
  }
  DAT_003ea8e8->unkd4e0 = value;
}
