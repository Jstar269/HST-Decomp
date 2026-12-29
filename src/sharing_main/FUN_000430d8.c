/* HSTMATCH module=hstp_trans_main.prx start=0x000430d8 end=0x000430e8 symbol=FUN_000430d8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the texture's setter; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern void FUN_00051d38(Texture *self, float value);

struct Font {
    char pad0[0x19074];
    Texture *texture;       /* 0x19074 */
};

void FUN_000430d8(struct Font *self, float value)
{
  FUN_00051d38(self->texture, value);
}
