/* HSTMATCH module=EBOOT.BIN start=0x00190738 end=0x00190744 symbol=FUN_00190738 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0xac field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0xac];
  u8 unkac;
  char padad[0x1d3];
  u32 unk280;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u8 FUN_00190738(Owner *self)
{
  return self->target->unkac;
}
