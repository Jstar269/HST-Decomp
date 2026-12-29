/* HSTMATCH module=hstp_trans_main.prx start=0x0023cd08 end=0x0023cd54 symbol=FUN_0023cd08 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the members come from the shared save-file header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

extern SaveFile *DAT_003ea8e8;

/* True when the byte at 0xe04f is zero and bit 1 of the byte at 0xc208 is clear. */
bool FUN_0023cd08(void)
{
  bool allowed = !DAT_003ea8e8->unke04f;
  if (allowed) {
    allowed = !(DAT_003ea8e8->unkc208 & 2);
  }
  return allowed;
}
