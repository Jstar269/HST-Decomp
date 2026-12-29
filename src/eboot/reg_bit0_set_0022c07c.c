/* HSTMATCH module=EBOOT.BIN start=0x0022c07c end=0x0022c0d4 symbol=FUN_0022c07c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): one shared save-file type and plain flag updates in place of two views of the block; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

/* Notes in the save data whether a lobby match is running. */
void FUN_0022c07c(int enable)
{
  if (enable) {
    DAT_003415a8->flags |= SAVE_FLAG_PLAYING;
  } else {
    DAT_003415a8->flags &= ~SAVE_FLAG_PLAYING;
  }
}
