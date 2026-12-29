/* HSTMATCH module=EBOOT.BIN start=0x000fb874 end=0x000fb880 symbol=FUN_000fb874 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag probe2); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x98 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x98];
  u32 unk98;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u32 FUN_000fb874(Owner *self)
{
  return self->target->unk98;
}
