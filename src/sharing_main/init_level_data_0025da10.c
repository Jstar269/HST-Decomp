/* HSTMATCH module=hstp_trans_main.prx start=0x0025da10 end=0x0025db14 symbol=FUN_0025da10 lang=c99 */
/* Reconstruction by an AI agent: port of init_level_data_0024d808.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/aityaku_table.h"

extern u8 DAT_003a4794;
extern u8 DAT_003b0388;
extern AityakuTable *DAT_003f3aac;
extern const char DAT_003a4774[];
extern const char DAT_003a4798[];
extern const char DAT_003a47c4[];
extern const char DAT_003a47c8[];
extern const char DAT_003a47d4[];
extern const char DAT_003a47f0[];
extern const char DAT_003a47fc[];
extern u64 FUN_00020f84(float);
extern int *FUN_00065884();
extern u32 FUN_00066260();
extern u32 *FUN_0008d97c();
extern void FUN_0025db14(const char *, ...);
extern void FUN_0025db40(AityakuTable *);

/* Construct the table: load the CSV, compute the thresholds and log them. */
AityakuTable *FUN_0025da10(AityakuTable *self)
{
  int level;
  u64 threshold;

  FUN_00065884();
  self->vtable = &DAT_003b0388;
  FUN_0008d97c(self->sub10);
  FUN_0008d97c(self->sub20);
  DAT_003f3aac = self;
  if (!FUN_00066260(self, DAT_003a4774, 1, 0, &DAT_003a4794)) {
    FUN_0025db14(DAT_003a4798, DAT_003a47c4, DAT_003a47c8, 15);
    for (;;) {
    }
  }
  FUN_0025db40(self);
  FUN_0025db14(DAT_003a47d4);
  FUN_0025db14(DAT_003a47f0);
  level = 0;
  do {
    threshold = FUN_00020f84(self->threshold[level]);
    FUN_0025db14(DAT_003a47fc, level + 1, (int)threshold, (int)((u64)threshold >> 0x20));
    level = level + 1;
  } while (level < AITYAKU_LEVELS);
  return self;
}
