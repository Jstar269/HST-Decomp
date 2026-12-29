/* HSTMATCH module=EBOOT.BIN start=0x00042ff4 end=0x00043004 symbol=FUN_00042ff4 lang=c99 */
/* Clone of src/sharing_main/FUN_000430d8.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes to the texture's setter; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern void FUN_00051398(Texture *self, float value);

struct Font {
    char pad0[0x19074];
    Texture *texture;       /* 0x19074 */
};

void FUN_00042ff4(struct Font *self, float value)
{
  FUN_00051398(self->texture, value);
}
