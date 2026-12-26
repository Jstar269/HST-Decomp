/* HSTMATCH module=hstp_trans_main.prx start=0x002612bc end=0x00261480 symbol=FUN_002612bc lang=c99 */
/* Clone of src/eboot/update_digits_00250f68.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/digit_display.h"

extern DigitConfigRow DAT_003a4fd4[];
extern int DAT_003a500c;
extern double FUN_0000c094(double, double);
extern double FUN_000221a0(int);
extern int FUN_0002227c(double);
extern void FUN_00105470(void *, int);

void FUN_002612bc(DigitDisplay *self, int value, int enabled)
{
  int i;
  int divisor;
  int base;
  PaneItem *item;
  if (enabled == 0) {
    FUN_00105470(self->unkbc, 1);
    FUN_00105470(self->unkac, 1);
    for (i = 0; i < 3; i++)
      FUN_00105470(self->digits[i], 1);
  } else if (value >= 0) {
    int index;
    DigitConfigRow *row;
    FUN_00105470(self->unkbc, 0);
    FUN_00105470(self->unkac, 1);
    base = DAT_003a500c;
    index = 0;
    row = DAT_003a4fd4;
    item = self->unkac;
    item->unk24 = base;
    item->unk28 = base;
    for (; index < 3; index++, row++) {
      divisor = FUN_0002227c(FUN_0000c094(10.0, FUN_000221a0(2 - index)));
      FUN_00105470(self->digits[index], value < divisor && index != 2);
      {
        int digit = row[5].unk08 + (value / divisor) % 10;
        PaneItem *target = self->digits[index];
        target->unk24 = digit;
        target->unk28 = digit;
      }
    }
  } else {
    int index;
    DigitConfigRow *row;
    FUN_00105470(self->unkbc, 0);
    FUN_00105470(self->unkac, 1);
    base = DAT_003a500c;
    index = 0;
    row = DAT_003a4fd4;
    item = self->unkac;
    item->unk24 = base;
    item->unk28 = base;
    for (; index < 3; index++, row++) {
      FUN_00105470(self->digits[index], 0);
      {
        int digit = row[5].unk08 + 10;
        PaneItem *target = self->digits[index];
        target->unk24 = digit;
        target->unk28 = digit;
      }
    }
  }
}
