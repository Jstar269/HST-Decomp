/* HSTMATCH module=EBOOT.BIN start=0x00051118 end=0x000511c4 symbol=FUN_00051118 lang=c99 */
/* Clone of src/sharing_main/init_fields_00051a2c.c (hstclone.py tag u3r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared texture type; the texture is passed to every helper; float and signed constants; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: typed FUN_00051398 as taking a float and passed 2000.0f; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern void FUN_00051398(Texture *self, float value);
extern void FUN_000513a0(Texture *self, int mode);
extern void FUN_000513e4(Texture *self, int mode);
extern void FUN_000513ec(Texture *self, int mode);
extern void FUN_000513f4(Texture *self, int mode);
extern void FUN_000513fc(Texture *self, int mode);

/* Start values of a texture without an image. */
void FUN_00051118(Texture *self)
{
  self->id = -1;
  self->width = 0;
  self->height = 0;
  self->invWidth = 1.0f;
  self->invHeight = 1.0f;
  self->unk24[0] = 0;
  self->unk24[1] = 0;
  self->unk24[2] = 0;
  self->unk24[3] = 0;
  self->unk24[4] = 0;
  self->unk24[5] = 0;
  FUN_00051398(self, 2000.0f);
  FUN_000513a0(self, 0);
  self->unk21 = 1;
  FUN_000513fc(self, 0);
  self->unk22 = 1;
  FUN_000513e4(self, 0);
  FUN_000513ec(self, 0);
  FUN_000513f4(self, 0);
}
