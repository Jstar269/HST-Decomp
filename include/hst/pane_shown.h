/* Panes that are drawn as a node list unless a flag at a fixed offset is set. */
#ifndef HST_PANE_SHOWN_H
#define HST_PANE_SHOWN_H

#include "hst/types.h"

/* Flag at +0x54. */
typedef struct PaneFlag54 {
  char pad00[0x54];
  u8 hidden;          /* 0x54 the draw functions do nothing while it is set */
} PaneFlag54;

/* Flag at +0x58. */
typedef struct PaneFlag58 {
  char pad00[0x58];
  u8 hidden;          /* 0x58 */
} PaneFlag58;

/* Flag at +0x78. */
typedef struct PaneFlag78 {
  char pad00[0x78];
  u8 hidden;          /* 0x78 */
} PaneFlag78;

#endif
