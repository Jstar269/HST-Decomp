/* HSTMATCH module=EBOOT.BIN start=0x001cdc9c end=0x001cdca8 symbol=FUN_001cdc9c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a matrix in its object; exact match verified; names and types await human review. */
#include "hst/vec.h"

struct Part_001cdc9c {
    char pad00[0x30];
    Float4x4 matrix;          /* 0x30 */
};

struct Unk_001cdc9c {
    char pad00[0x70];
    struct Part_001cdc9c *unk70; /* 0x70 */
};

Float4x4 *FUN_001cdc9c(struct Unk_001cdc9c *self)
{
  return &self->unk70->matrix;
}
