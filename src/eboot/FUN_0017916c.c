/* HSTMATCH module=EBOOT.BIN start=0x0017916c end=0x00179178 symbol=FUN_0017916c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x1d4 and its 0x4 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x4];
  u32 unk4;
} Target;

typedef struct {
  char pad00[0x1d4];
  Target *target;
} Owner;

u32 FUN_0017916c(Owner *self)
{
  return self->target->unk4;
}
