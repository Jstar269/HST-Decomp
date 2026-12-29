/* HSTMATCH module=EBOOT.BIN start=0x001ea8d0 end=0x001ea8dc symbol=FUN_001ea8d0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): type the indirect field at 0x424; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x424];
  u8 unk424;
} Target;

void FUN_001ea8d0(Target **slot, u8 value)
{
  (*slot)->unk424 = value;
}
