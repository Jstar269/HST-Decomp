/* Emoji input pane: the loaded layout, three child lookups and some start values. */
#ifndef HST_EMOJI_PANE_H
#define HST_EMOJI_PANE_H

#include "hst/inp_panes.h"

typedef struct EmojiPane {
  PaneBase *layout;       /* 0x00 */
  char pad04[0x10];
  PaneLayer *emoji;       /* 0x14 child "emoji" of the layout */
  PaneItem *info;         /* 0x18 child "inp_info0" */
  PaneItem *bg;           /* 0x1c child "inp_bg0" */
  int infoRange;          /* 0x20 copy of the info child's word at 0x24 */
  int bgRange;            /* 0x24 copy of the bg child's word at 0x24 */
  char pad28[0x83c - 0x28];
  float unk83c[4];        /* 0x83c */
  char pad84c[0x860 - 0x84c];
  float unk860[4];        /* 0x860 */
} EmojiPane;

#endif
