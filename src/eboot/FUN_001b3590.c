/* HSTMATCH module=EBOOT.BIN start=0x001b3590 end=0x001b359c symbol=FUN_001b3590 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x7dd; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x7dd];
  u8 unk7dd;
} Target;

void FUN_001b3590(Target **slot, u8 value)
{
  (*slot)->unk7dd = value;
}
