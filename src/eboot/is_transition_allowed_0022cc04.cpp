/* HSTMATCH module=EBOOT.BIN start=0x0022cc04 end=0x0022cc54 symbol=FUN_0022cc04 lang=c++ */
/* Reconstruction by an AI agent (external matching lane) from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): logical negations of the two flags of the shared save-file header in place of the exclusive-or tests; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern "C" {
extern SaveFile *DAT_003415a8;
bool FUN_0022cc04(void);
}

static inline bool HasUnkE04f() { return DAT_003415a8->unke04f != 0; }
static inline bool HasUnkC208() { return (DAT_003415a8->unkc208 & 2) != 0; }

/* True when the byte at 0xe04f is zero and bit 1 of the byte at 0xc208 is clear. */
bool FUN_0022cc04(void)
{
  return !HasUnkE04f() && !HasUnkC208();
}
