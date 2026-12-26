/* HSTMATCH module=hstp_trans_main.prx start=0x00105224 end=0x0010532c symbol=FUN_00105224 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

#define SLOT_TABLE_COUNT 50
#define SLOT_NAME_SIZE 0x41

extern char DAT_0037f75c[];
extern char DAT_0037f788[];
extern char DAT_0037f7a4[];
extern char DAT_0037f7b0[];
extern u32 DAT_003e46d4[];
extern u32 DAT_003e479c;
extern char DAT_003e3a20[];
extern void FUN_0010532c(const char *, const char *, const char *, int);
extern void *FUN_000114c0(void *, int, int);
extern char *FUN_00014788(char *, const char *);
extern char *FUN_000149a8(char *, const char *);

void FUN_00105224(const char *name, u32 handle)
{
  u32 *entry;
  u32 i;
  char *dst;

  if (DAT_003e479c >= SLOT_TABLE_COUNT - 1) {
    FUN_0010532c(DAT_0037f75c, DAT_0037f788, DAT_0037f7a4, 102);
    for (;;) {
    }
  }
  if (DAT_003e479c == 0) {
    FUN_000114c0(DAT_003e46d4, 0, SLOT_TABLE_COUNT * 4);
  }
  i = 0;
  entry = DAT_003e46d4;
  do {
    if (*entry == 0) {
      dst = DAT_003e3a20 + i * SLOT_NAME_SIZE;
      FUN_000149a8(dst, name);
      FUN_00014788(dst, DAT_0037f7b0);
      DAT_003e46d4[i] = handle;
      DAT_003e479c = DAT_003e479c + 1;
      return;
    }
    i = i + 1;
    entry = entry + 1;
  } while (i < SLOT_TABLE_COUNT);
}
