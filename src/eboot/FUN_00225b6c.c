/* HSTMATCH module=EBOOT.BIN start=0x00225b6c end=0x00225b78 symbol=FUN_00225b6c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x30 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x30];
  u32 unk30;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

extern void FUN_000f6b0c();

void FUN_00225b6c(Owner *self)
{
  FUN_000f6b0c(self->target->unk30);
}
