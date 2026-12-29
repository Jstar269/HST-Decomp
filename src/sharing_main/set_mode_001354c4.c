/* HSTMATCH module=hstp_trans_main.prx start=0x001354c4 end=0x00135a38 symbol=FUN_001354c4 lang=c99 rodata=0x002d1884 */
/* Reconstruction by an AI agent: port of set_mode_0012a254.c from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): Avatar of hst/avatar_obj.h and its GetAvatarMode(); exact match verified; names and types await human review. MATCH-PENDING matching idiom: GetAvatarMode() is used only here, so that the mode is loaded again for the copy; with a plain read the load is shared. */
#include "hst/avatar_obj.h"

extern const char DAT_003819b8[];
extern const char DAT_00381a20[];
extern const char DAT_003819f0[];
extern void FUN_00131f8c(const char *, ...);
extern const char DAT_00381a18[];
extern const char DAT_003819e4[];
extern const char DAT_00381a0c[];
extern const char DAT_003819fc[];
extern const char DAT_00381a04[];


extern int DAT_003e47f8;
extern int DAT_003e47fc;
extern int DAT_003e4830;
extern int DAT_003e4858;
extern int DAT_003e4868;
extern int DAT_003e4890;
extern int DAT_003e4894;
extern int DAT_003e4898;
extern int DAT_003e489c;
extern int DAT_003e48a0;

extern unsigned char FUN_000587ac(float f, AvatarSkel *h, int a, int b);
extern void FUN_0013671c(Avatar *self, int a, float f, int b);
extern int FUN_00136b98(Avatar *self, int p, int n);
extern void FUN_001361c0(Avatar *self, int addr, int a, float f, int b, int p, int c);
extern void FUN_001367cc(Avatar *self, int p);
extern void FUN_00136840(Avatar *self, int p);

void FUN_001354c4(Avatar *self, int mode, int sub, int force)
{
  if (self->unk190 != mode || force != 0) {
    self->unk194 = GetAvatarMode(self);
    self->unk190 = mode;
    self->unk250 = 0;
    switch (mode) {
    case 0:
      if (force != 0 && self->skel != 0)
        FUN_000587ac(0.0f, self->skel, 0, -1);
      FUN_0013671c(self, 1, -1.0f, sub == 0);
      break;
    case 1:
      FUN_001361c0(self, DAT_003e4830 + (self->unk358 * 3 + FUN_00136b98(self, self->unk35c, mode)), 1, -1.0f, 0, 1, 1);
      break;
    case 2:
      FUN_001361c0(self, DAT_003e4858 + FUN_00136b98(self, self->unk35c, mode), 1, -1.0f, 0, 1, 1);
      break;
    case 3:
      FUN_001361c0(self, DAT_003e4868 + FUN_00136b98(self, self->unk35c, mode), 1, -1.0f, 0, 1, 1);
      break;
    case 4:
      FUN_001367cc(self, 1);
      break;
    case 5:
      FUN_00136840(self, 1);
      break;
    case 6:
      if (!(sub >= 0)) { FUN_00131f8c(DAT_003819b8, DAT_003819e4, DAT_003819f0, 1484); for (;;) {} }
      if (!(sub < 8)) { FUN_00131f8c(DAT_003819b8, DAT_003819fc, DAT_003819f0, 1485); for (;;) {} }
      FUN_001361c0(self, DAT_003e4890 + sub, sub >= 6, -1.0f, 0, 1, 1);
      break;
    case 7:
      if (!(sub >= 0)) { FUN_00131f8c(DAT_003819b8, DAT_003819e4, DAT_003819f0, 1490); for (;;) {} }
      if (!(sub < 6)) { FUN_00131f8c(DAT_003819b8, DAT_00381a04, DAT_003819f0, 1491); for (;;) {} }
      FUN_001361c0(self, DAT_003e4894 + sub, sub == 4, -1.0f, 0, 1, 1);
      break;
    case 8:
      if (!(sub >= 0)) { FUN_00131f8c(DAT_003819b8, DAT_003819e4, DAT_003819f0, 1496); for (;;) {} }
      if (!(sub < 8)) { FUN_00131f8c(DAT_003819b8, DAT_003819fc, DAT_003819f0, 1497); for (;;) {} }
      FUN_001361c0(self, DAT_003e4898 + sub, sub != 1, -1.0f, 0, 1, 1);
      break;
    case 9:
      if (!(sub >= 0)) { FUN_00131f8c(DAT_003819b8, DAT_003819e4, DAT_003819f0, 1502); for (;;) {} }
      if (!(sub < 10)) { FUN_00131f8c(DAT_003819b8, DAT_00381a0c, DAT_003819f0, 1503); for (;;) {} }
      FUN_001361c0(self, DAT_003e489c + sub, sub >= 4, -1.0f, 0, 1, 1);
      break;
    case 10:
      if (!(sub >= 0)) { FUN_00131f8c(DAT_003819b8, DAT_003819e4, DAT_003819f0, 1508); for (;;) {} }
      if (!(sub < 3)) { FUN_00131f8c(DAT_003819b8, DAT_00381a18, DAT_003819f0, 1509); for (;;) {} }
      FUN_001361c0(self, DAT_003e48a0 + sub, sub < 2, -1.0f, 0, 1, 1);
      break;
    case 11:
      FUN_00136840(self, 1);
      break;
    case 12:
      FUN_00136840(self, 1);
      break;
    case 13:
      if (FUN_00136b98(self, self->unk35c, 0) == 3 && self->unk354 == 1)
        FUN_001361c0(self, DAT_003e47fc, 1, -1.0f, 0, 1, 1);
      else
        FUN_001361c0(self, DAT_003e47f8, 1, -1.0f, 0, 1, 1);
      break;
    default:
      FUN_00131f8c(DAT_003819b8, DAT_00381a20, DAT_003819f0, 1531);
      for (;;) {}
    }
  }
}
