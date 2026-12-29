/* HSTMATCH module=EBOOT.BIN start=0x0022c0f4 end=0x0022c15c symbol=FUN_0022c0f4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): one shared save-file type and plain flag updates in place of two views of the block; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003415a8;

/* Sets or clears the second flag and stores the value that belongs to it. */
void FUN_0022c0f4(int enable, u32 value)
{
  if (enable) {
    DAT_003415a8->flags |= SAVE_FLAG_UNK2;
  } else {
    DAT_003415a8->flags &= ~SAVE_FLAG_UNK2;
  }
  DAT_003415a8->unkd4e0 = value;
}
