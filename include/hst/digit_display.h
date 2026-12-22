/* The three digit items and the 12-byte configuration records of the digit table. */
#ifndef HST_DIGIT_DISPLAY_H
#define HST_DIGIT_DISPLAY_H

#include "hst/inp_panes.h"

typedef struct DigitConfigRow {
  int unk00;
  int unk04;
  int unk08;
} DigitConfigRow;

typedef struct DigitDisplay {
  char pad00[0xac];
  PaneItem *unkac;       /* 0xac */
  PaneItem *digits[3];   /* 0xb0 */
  PaneItem *unkbc;       /* 0xbc */
} DigitDisplay;

#endif
