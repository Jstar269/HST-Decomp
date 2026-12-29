/* HSTMATCH module=EBOOT.BIN start=0x0026c470 end=0x0026c47c symbol=FUN_0026c470 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent (Codex, gpt-6.3-astra): read the Sub field at 0xdc; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Sub {
    char pad00[0xdc];
    u32 unkdc;
} Sub;

typedef struct SubOwner {
    char pad00[0x58];
    Sub *object;
} SubOwner;

u32 FUN_0026c470(SubOwner *self)
{
  return self->object->unkdc;
}
