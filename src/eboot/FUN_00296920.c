/* HSTMATCH module=EBOOT.BIN start=0x00296920 end=0x0029692c symbol=FUN_00296920 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the pointer at 0x3c and its 0x331 field; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x331];
  u8 unk331;
} Target;

typedef struct {
  char pad00[0x3c];
  Target *target;
} Owner;

u8 FUN_00296920(Owner *self)
{
  return self->target->unk331;
}
