/* HSTMATCH module=EBOOT.BIN start=0x00250f68 end=0x0025112c symbol=FUN_00250f68 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/digit_display.h"

extern DigitConfigRow DAT_002fc4e0[];
extern int DAT_002fc518;
extern double FUN_0000c07c(double, double);
extern double FUN_00022178(int);
extern int FUN_00022254(double);
extern void FUN_000ffb3c(void *, int);

void FUN_00250f68(DigitDisplay *self, int value, int enabled)
{
  int i;
  int divisor;
  int base;
  PaneItem *item;
  if (enabled == 0) {
    FUN_000ffb3c(self->unkbc, 1);
    FUN_000ffb3c(self->unkac, 1);
    for (i = 0; i < 3; i++)
      FUN_000ffb3c(self->digits[i], 1);
  } else if (value >= 0) {
    int index;
    DigitConfigRow *row;
    FUN_000ffb3c(self->unkbc, 0);
    FUN_000ffb3c(self->unkac, 1);
    base = DAT_002fc518;
    index = 0;
    row = DAT_002fc4e0;
    item = self->unkac;
    item->unk24 = base;
    item->unk28 = base;
    for (; index < 3; index++, row++) {
      divisor = FUN_00022254(FUN_0000c07c(10.0, FUN_00022178(2 - index)));
      FUN_000ffb3c(self->digits[index], value < divisor && index != 2);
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
    FUN_000ffb3c(self->unkbc, 0);
    FUN_000ffb3c(self->unkac, 1);
    base = DAT_002fc518;
    index = 0;
    row = DAT_002fc4e0;
    item = self->unkac;
    item->unk24 = base;
    item->unk28 = base;
    for (; index < 3; index++, row++) {
      FUN_000ffb3c(self->digits[index], 0);
      {
        int digit = row[5].unk08 + 10;
        PaneItem *target = self->digits[index];
        target->unk24 = digit;
        target->unk28 = digit;
      }
    }
  }
}
