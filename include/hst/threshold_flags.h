/* Per-player threshold flag bytes: two banks of four, set when a gauge ratio crosses a limit. */
#ifndef HST_THRESHOLD_FLAGS_H
#define HST_THRESHOLD_FLAGS_H

#include "hst/types.h"

enum { THRESHOLD_SLOTS = 4 };

typedef struct ThresholdFlags {
  char pad00[0x95];
  u8 low[THRESHOLD_SLOTS];  /* 0x95 set once the ratio reaches the low limit */
  u8 high[THRESHOLD_SLOTS]; /* 0x99 set once the ratio reaches the high limit */
} ThresholdFlags;

typedef struct ThresholdPlayer {
  char pad0[0x148];
  int slot;                  /* 0x148 number of the player, the index into both banks */
  char pad1[0x41c - 0x14c];
  int gauge;                 /* 0x41c current gauge value */
  char pad2[0x5bc - 0x420];
  int sound_pos;             /* 0x5bc argument for the positional sound lookup */
} ThresholdPlayer;

#endif
