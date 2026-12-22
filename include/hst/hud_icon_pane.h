/* Icon pane of the 0xf0e00 sources: two icon pairs and a status icon whose frame range follows the match state. */
#ifndef HST_HUD_ICON_PANE_H
#define HST_HUD_ICON_PANE_H

#include "hst/inp_panes.h"
#include "hst/pos_layer.h"

#define HUD_ICON_PAIRS 2

/* Row of the icon frame table at 0x002d74f8 (12 bytes); only the third word is read. */
typedef struct IconFrameRow {
  int unk0;
  int unk4;
  int frame;                           /* 0x8 */
} IconFrameRow;

typedef struct HudIconPane {
  PaneBase base;                       /* 0x00 */
  int unk58;                           /* 0x58 */
  PosLayer *layerA;                    /* 0x5c */
  PosLayer *layerB;                    /* 0x60 */
  char pad64[4];
  PaneItem *itemA[HUD_ICON_PAIRS];     /* 0x68 */
  PaneItem *itemB[HUD_ICON_PAIRS];     /* 0x70 */
  char pad78[4];
  PaneItem *itemC;                     /* 0x7c status icon */
  char pad80[0x98 - 0x80];
  int base_frame[HUD_ICON_PAIRS];      /* 0x98 frame offset per pair, set by the caller */
  unsigned char unka0;                 /* 0xa0 1 while the status icon is hidden by the first four tests */
} HudIconPane;

#endif
