/* HSTMATCH module=EBOOT.BIN start=0x001eab08 end=0x001eab18 symbol=FUN_001eab08 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the referenced PaneOwner member; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct PaneOwner {
    char pad00[0x3e4];
    int unk3e4;
} PaneOwner;

bool FUN_001eab08(PaneOwner **ref)
{
  return (*ref)->unk3e4 != 0;
}
