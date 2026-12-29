/* Layout pane built from inpane_sabu.lay: three position layers and nine named items. */
#ifndef HST_SABU_PANE_H
#define HST_SABU_PANE_H

#include "hst/types.h"
#include "hst/pos_layer.h"
#include "hst/inp_panes.h"

#define SABU_LAYER_COUNT 3
#define SABU_ITEM_COUNT 9

typedef struct SabuPane {
  void *vtbl;                          /* 0x00 */
  char pad04[0x50];
  PANE_LIST(PosLayer *, layer, SABU_LAYER_COUNT); /* 0x54 */
  PANE_LIST(PaneItem *, item, SABU_ITEM_COUNT); /* 0x60 */
  u8 unk84;                            /* 0x84 while nonzero the layer positions are not updated */
  char pad85[3];
  int counter;                         /* 0x88 updates run */
  int unk8c;                           /* 0x8c layer that stays lit in mode 1 */
  int mode;                            /* 0x90 0: lit by flags, 1: only layer unk8c; 2 after construction */
  float weight[SABU_LAYER_COUNT];      /* 0x94 per-layer fade level 0..1 */
  u8 shown[SABU_LAYER_COUNT];          /* 0xa0 per-layer wish to be lit */
  char pada3;
  int unka4;                           /* 0xa4 sign picks the side the layers are offset to */
} SabuPane;

#endif
