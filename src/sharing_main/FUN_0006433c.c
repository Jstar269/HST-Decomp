/* HSTMATCH module=hstp_trans_main.prx start=0x0006433c end=0x00064364 symbol=FUN_0006433c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the texture's setter; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/texture.h"

extern char DAT_003ba4b0[];
extern u32 FUN_00050e10(void *system);
extern void FUN_00051d38(Texture *self, float value);

struct Unk_0006433c {
    char pad0[4];
    Texture *texture;       /* 0x04 */
};

void FUN_0006433c(struct Unk_0006433c *self, float value)
{
  FUN_00051d38(self->texture, value);
  FUN_00050e10(DAT_003ba4b0);
}
