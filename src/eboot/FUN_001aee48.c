/* HSTMATCH module=EBOOT.BIN start=0x001aee48 end=0x001aee54 symbol=FUN_001aee48 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the ListScreen field at 0xaa4; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct ListScreen {
    char pad00[0xaa4];
    u8 unkaa4;
} ListScreen;

typedef struct ListScreenOwner {
    char pad00[0x8];
    ListScreen *object;
} ListScreenOwner;

u8 FUN_001aee48(ListScreenOwner *self)
{
  return self->object->unkaa4;
}
