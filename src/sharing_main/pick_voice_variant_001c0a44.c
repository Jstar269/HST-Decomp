/* HSTMATCH module=hstp_trans_main.prx start=0x001c0a44 end=0x001c0b98 symbol=FUN_001c0a44 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct VoicePrefix {
  const char *prefix;
  int count;
} VoicePrefix;

extern VoicePrefix DAT_0039145c[];
extern u32 DAT_003eaac8;
extern u8 DAT_003eaaf6;
extern char DAT_00390e3c[];
extern char DAT_00391474[];
extern char DAT_00390e78[];
extern void FUN_001bd5cc(const char *, const char *, const char *, int);
extern int FUN_00014a40(const char *);
extern int FUN_00014a58(const char *, const char *, int);

int FUN_001c0a44(const char *name, u32 seed)
{
  int res;
  char last;
  unsigned int i;

  if (name == 0) {
    FUN_001bd5cc(DAT_00390e3c, DAT_00391474, DAT_00390e78, 4087);
    for (;;) {
    }
  }
  res = -1;
  last = name[FUN_00014a40(name) - 1];
  DAT_003eaac8 = seed;
  if (last == '*') {
    for (i = 0; i < 3; i++) {
      if (FUN_00014a58(name, DAT_0039145c[i].prefix, FUN_00014a40(DAT_0039145c[i].prefix)) == 0) {
        if (DAT_003eaaf6 != 0) {
          res = 0;
        } else {
          u32 r = DAT_003eaac8 * 214013 + 2531011;
          DAT_003eaac8 = r;
          res = (int)((r >> 16) & 0x7fff) % DAT_0039145c[i].count;
        }
        break;
      }
    }
  } else {
    res = last - 'a';
  }
  if (res < 0) {
    res = 0;
  }
  if (res >= 10) {
    res = 0;
  }
  return res;
}
