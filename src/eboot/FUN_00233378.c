/* HSTMATCH module=EBOOT.BIN start=0x00233378 end=0x00233384 symbol=FUN_00233378 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x1e0; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x1e0];
  u32 unk1e0;
} Target;

u32 FUN_00233378(Target **slot)
{
  return (*slot)->unk1e0;
}
