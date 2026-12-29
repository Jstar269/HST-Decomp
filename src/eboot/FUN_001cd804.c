/* HSTMATCH module=EBOOT.BIN start=0x001cd804 end=0x001cd810 symbol=FUN_001cd804 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the StateData field at 0x2c; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct StateData {
    char pad00[0x2c];
    u32 unk2c;
} StateData;

typedef struct StateDataOwner {
    char pad00[0x15c];
    StateData *object;
} StateDataOwner;

u32 FUN_001cd804(StateDataOwner *self)
{
  return self->object->unk2c;
}
