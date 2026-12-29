/* HSTMATCH module=EBOOT.BIN start=0x0015a844 end=0x0015aa1c symbol=FUN_0015a844 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): selected the first available hint using the profile flags and typed scan state; exact match verified; names and types await human review. */
#include "hst/profile_data.h"

typedef struct HintScan {
  int unk00;
  unsigned int hint;
  unsigned int unk08;
  char pad0c[0xc];
  unsigned int noHint;
  unsigned char unk1c;
} HintScan;

extern ProfileData *DAT_00340400;
extern unsigned char DAT_00340408;
extern void FUN_0015b6a4(HintScan *, unsigned int, int, int);
extern int FUN_0015d16c(HintScan *, unsigned int);

unsigned int FUN_0015a844(HintScan *self)
{
  signed char flags;
  unsigned int result;

  self->noHint = 0;
  self->unk1c = 1;
  self->unk08 = 0x5a;
  flags = (signed char)DAT_00340400->flag_bits;
  if (DAT_00340408 != 0) {
    self->hint = 0xffffffff;
    FUN_0015b6a4(self,1,1,1);
    result = 0xd0;
  }
  else {
    if ((flags & 1) && FUN_0015d16c(self,0xd0) == 0) {
      self->hint = 0xd0;
      FUN_0015b6a4(self,self->hint,0,1);
    }
    else if ((flags & 2) && FUN_0015d16c(self,0xd1) == 0) {
      self->hint = 0xd1;
      FUN_0015b6a4(self,self->hint,0,1);
    }
    else if ((flags & 4) && FUN_0015d16c(self,0xd2) == 0) {
      self->hint = 0xd2;
      FUN_0015b6a4(self,self->hint,0,1);
    }
    else if ((flags & 8) && FUN_0015d16c(self,0xd3) == 0) {
      self->hint = 0xd3;
      FUN_0015b6a4(self,self->hint,0,1);
    }
    else if ((flags & 0x10) && FUN_0015d16c(self,0xd4) == 0) {
      self->hint = 0xd4;
      FUN_0015b6a4(self,self->hint,0,1);
    }
    else {
      self->hint = 0xffffffff;
      self->noHint = 1;
    }
    result = self->hint;
  }
  return result;
}
