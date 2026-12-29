/* HSTMATCH module=EBOOT.BIN start=0x0021b2f4 end=0x0021b328 symbol=FUN_0021b2f4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64b) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the draw function; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0021b2f4 {
    char pad00[0x5c];
    u8 unk5c;                 /* 0x5c */
    char pad5d[0x8c - 0x5d];
    int unk8c;                /* 0x8c tick count */
};

extern void FUN_001031e8(struct Unk_0021b2f4 *self);

/* Draws the object while the tick count is positive and the flag at 0x5c is clear. */
void FUN_0021b2f4(struct Unk_0021b2f4 *self)
{
  if (self->unk8c > 0 && !self->unk5c) {
    FUN_001031e8(self);
  }
}
