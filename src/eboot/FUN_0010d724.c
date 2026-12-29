/* HSTMATCH module=EBOOT.BIN start=0x0010d724 end=0x0010d74c symbol=FUN_0010d724 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on; exact match verified; names and types await human review. */
#include "hst/types.h"

struct Unk_0010d724 {
    char pad00[0xf8];
    u32 unkf8;                /* 0xf8 */
};

extern void FUN_00102370(struct Unk_0010d724 *self);

void FUN_0010d724(struct Unk_0010d724 *self)
{
  FUN_00102370(self);
  self->unkf8 = 0;
}
