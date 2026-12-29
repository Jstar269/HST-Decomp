/* HSTMATCH module=EBOOT.BIN start=0x0012a254 end=0x0012a5cc symbol=FUN_0012a254 rodata=0x002c14a4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): Avatar of hst/avatar_obj.h and its GetAvatarMode(); exact match verified; names and types await human review. MATCH-PENDING matching idiom: GetAvatarMode() is used only here, so that the mode is loaded again for the copy; with a plain read the load is shared. */
#include "hst/avatar_obj.h"

extern int DAT_0033b4b8;
extern int DAT_0033b4bc;
extern int DAT_0033b4f0;
extern int DAT_0033b518;
extern int DAT_0033b528;
extern int DAT_0033b550;
extern int DAT_0033b554;
extern int DAT_0033b558;
extern int DAT_0033b55c;
extern int DAT_0033b560;

extern unsigned char FUN_00057b58(float f, AvatarSkel *h, int a, int b);
extern void FUN_0012b2b0(Avatar *self, int a, float f, int b);
extern int FUN_0012b72c(Avatar *self, int p, int n);
extern void FUN_0012ad54(Avatar *self, int addr, int a, float f, int b, int p, int c);
extern void FUN_0012b360(Avatar *self, int p);
extern void FUN_0012b3d4(Avatar *self, int p);

/* Puts the avatar into a mode and starts the mode's motion; an avatar that is in it already only when forced. */
void FUN_0012a254(Avatar *self, int mode, int sub, int force)
{
  if (self->unk190 != mode || force != 0) {
    self->unk194 = GetAvatarMode(self);
    self->unk190 = mode;
    self->unk250 = 0;
    switch (mode) {
    case 0:
      if (force != 0 && self->skel != 0)
        FUN_00057b58(0.0f, self->skel, 0, -1);
      FUN_0012b2b0(self, 1, -1.0f, sub == 0);
      break;
    case 1:
      FUN_0012ad54(self, DAT_0033b4f0 + (self->unk358 * 3 + FUN_0012b72c(self, self->unk35c, mode)), 1, -1.0f, 0, 1, 1);
      break;
    case 2:
      FUN_0012ad54(self, DAT_0033b518 + FUN_0012b72c(self, self->unk35c, mode), 1, -1.0f, 0, 1, 1);
      break;
    case 3:
      FUN_0012ad54(self, DAT_0033b528 + FUN_0012b72c(self, self->unk35c, mode), 1, -1.0f, 0, 1, 1);
      break;
    case 4:
      FUN_0012b360(self, 1);
      break;
    case 5:
      FUN_0012b3d4(self, 1);
      break;
    case 6:
      FUN_0012ad54(self, DAT_0033b550 + sub, sub >= 6, -1.0f, 0, 1, 1);
      break;
    case 7:
      FUN_0012ad54(self, DAT_0033b554 + sub, sub == 4, -1.0f, 0, 1, 1);
      break;
    case 8:
      FUN_0012ad54(self, DAT_0033b558 + sub, sub != 1, -1.0f, 0, 1, 1);
      break;
    case 9:
      FUN_0012ad54(self, DAT_0033b55c + sub, sub >= 4, -1.0f, 0, 1, 1);
      break;
    case 10:
      FUN_0012ad54(self, DAT_0033b560 + sub, sub < 2, -1.0f, 0, 1, 1);
      break;
    case 11:
      FUN_0012b3d4(self, 1);
      break;
    case 12:
      FUN_0012b3d4(self, 1);
      break;
    case 13:
      if (FUN_0012b72c(self, self->unk35c, 0) == 3 && self->unk354 == 1)
        FUN_0012ad54(self, DAT_0033b4bc, 1, -1.0f, 0, 1, 1);
      else
        FUN_0012ad54(self, DAT_0033b4b8, 1, -1.0f, 0, 1, 1);
      break;
    }
  }
}
