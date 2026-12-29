/* HSTMATCH module=EBOOT.BIN start=0x0029e0f0 end=0x0029e0fc symbol=FUN_0029e0f0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent (Codex, gpt-6.3-astra): read the Detail field at 0x24; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Detail {
    char pad00[0x24];
    u8 unk24;
    char pad25[0x3];
    u32 unk28;
} Detail;

typedef struct DetailOwner {
    char pad00[0x3c];
    Detail *object;
} DetailOwner;

u8 FUN_0029e0f0(DetailOwner *self)
{
  return self->object->unk24;
}
