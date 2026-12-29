/* HSTMATCH module=EBOOT.BIN start=0x0012d75c end=0x0012d76c symbol=FUN_0012d75c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x4 and its 0x8c field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x8c];
  int unk8c;
} Target;

typedef struct {
  char pad00[0x4];
  Target *target;
} Owner;

bool FUN_0012d75c(Owner *self)
{
  return self->target->unk8c != 0;
}
