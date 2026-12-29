/* HSTMATCH module=EBOOT.BIN start=0x00063478 end=0x000634a0 symbol=FUN_00063478 lang=c99 */
/* Clone of src/sharing_main/FUN_0006433c.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the texture's setter; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/texture.h"

extern char DAT_00311170[];
extern u32 FUN_00050534(void *system);
extern void FUN_00051398(Texture *self, float value);

struct Unk_00063478 {
    char pad0[4];
    Texture *texture;       /* 0x04 */
};

void FUN_00063478(struct Unk_00063478 *self, float value)
{
  FUN_00051398(self->texture, value);
  FUN_00050534(DAT_00311170);
}
