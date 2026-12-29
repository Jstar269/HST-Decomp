/* HSTMATCH module=EBOOT.BIN start=0x0029e0fc end=0x0029e108 symbol=FUN_0029e0fc lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x28 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x8];
  int unk8;
  char pad0c[0x1c];
  u32 unk28;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u32 FUN_0029e0fc(Owner *self)
{
  return self->target->unk28;
}
