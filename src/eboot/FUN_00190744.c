/* HSTMATCH module=EBOOT.BIN start=0x00190744 end=0x00190750 symbol=FUN_00190744 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the Status field at 0xad; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Status {
    char pad00[0x8];
    int unk08;
    char pad0c[0xa1];
    u8 unkad;
} Status;

typedef struct StatusOwner {
    char pad00[0x3c];
    Status *object;
} StatusOwner;

u8 FUN_00190744(StatusOwner *self)
{
  return self->object->unkad;
}
