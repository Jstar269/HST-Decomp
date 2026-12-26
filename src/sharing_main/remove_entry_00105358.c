/* HSTMATCH module=hstp_trans_main.prx start=0x00105358 end=0x00105470 symbol=FUN_00105358 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

#define SLOT_TABLE_COUNT 50
#define SLOT_NAME_SIZE 0x41

extern u32 DAT_003e479c;
extern char DAT_003e3a20[];
extern u32 DAT_003e46d4[];
extern char DAT_0037f75c[];
extern char DAT_0037f7b8[];
extern char DAT_0037f7a4[];
extern char DAT_0037f7b0[];
extern void FUN_0010532c(const char *, const char *, const char *, int);
extern int FUN_00014a40(void);
extern void FUN_000149a8(char *, const char *);
extern void FUN_00014788(char *, const char *);
extern int FUN_00014934(char *, char *);

void FUN_00105358(const char *param)
{
  char buf[256];
  unsigned int i;
  char *p;

  if (DAT_003e479c == 0 || FUN_00014a40() == 0) {
    return;
  }
  if (DAT_003e479c >= SLOT_TABLE_COUNT) {
    FUN_0010532c(DAT_0037f75c, DAT_0037f7b8, DAT_0037f7a4, 126);
    for (;;) {
    }
  }
  FUN_000149a8(buf, param);
  FUN_00014788(buf, DAT_0037f7b0);
  i = 0;
  p = DAT_003e3a20;
  do {
    if (FUN_00014934(buf, p) == 0) {
      DAT_003e3a20[i * SLOT_NAME_SIZE] = 0;
      DAT_003e46d4[i] = 0;
      DAT_003e479c = DAT_003e479c - 1;
      return;
    }
    i++;
    p += SLOT_NAME_SIZE;
  } while (i < SLOT_TABLE_COUNT);
}
