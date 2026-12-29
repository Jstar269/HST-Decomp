/* HSTMATCH module=hstp_trans_main.prx start=0x0023bb30 end=0x0023bb88 symbol=FUN_0023bb30 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (adapted from the exact EBOOT sibling src/eboot/reg_bit0_set_0022c07c.c, same instruction shape: the register block pointer is DAT_003ea8e8); corrected by an AI agent (Claude Code, claude-opus-5-6): one shared save-file type and plain flag updates in place of two views of the block; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

/* Notes in the save data whether a lobby match is running. */
void FUN_0023bb30(int enable)
{
  if (enable) {
    DAT_003ea8e8->flags |= SAVE_FLAG_PLAYING;
  } else {
    DAT_003ea8e8->flags &= ~SAVE_FLAG_PLAYING;
  }
}
