/* HSTMATCH module=hstp_trans_main.prx start=0x00051a2c end=0x00051ad8 symbol=FUN_00051a2c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: typed FUN_00051d38 as taking a float and passed 2000.0f; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared texture type; the texture is passed to every helper; float and signed constants; exact match verified; names and types await human review. */
#include "hst/texture.h"

extern void FUN_00051d38(Texture *self, float value);
extern void FUN_00051d40(Texture *self, int mode);
extern void FUN_00051d84(Texture *self, int mode);
extern void FUN_00051d8c(Texture *self, int mode);
extern void FUN_00051d94(Texture *self, int mode);
extern void FUN_00051d9c(Texture *self, int mode);

/* Start values of a texture without an image. */
void FUN_00051a2c(Texture *self)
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
  FUN_00051d38(self, 2000.0f);
  FUN_00051d40(self, 0);
  self->unk21 = 1;
  FUN_00051d9c(self, 0);
  self->unk22 = 1;
  FUN_00051d84(self, 0);
  FUN_00051d8c(self, 0);
  FUN_00051d94(self, 0);
}
