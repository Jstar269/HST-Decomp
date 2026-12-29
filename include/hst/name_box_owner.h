/* Owner of a name panel: item list, two short name buffers and the panel pointer. */
#ifndef HST_NAME_BOX_OWNER_H
#define HST_NAME_BOX_OWNER_H

#include "hst/panel_data.h"

/* Name buffers hold fewer than this many characters. */
#define NAME_BOX_NAME_LIMIT 0x10

typedef struct NameBoxItem {
  char pad00[0x34];
  int kind;                    /* 0x34 index of the item name in its text bank */
} NameBoxItem;

typedef struct NameBoxOwner {
  char pad00[0x4c];
  NameBoxItem **items;         /* 0x4c */
  char pad50[0x104 - 0x50];
  char nameA[NAME_BOX_NAME_LIMIT];  /* 0x104 */
  char nameB[NAME_BOX_NAME_LIMIT];  /* 0x114 */
  char pad124[0x15c - 0x124];
  PanelData *panel;            /* 0x15c */
  char pad160[0x10];
  struct NameBoxInfo *info;    /* 0x170 */
} NameBoxOwner;

typedef struct NameBoxLayout {
  char pad00[0x6d];
  u8 unk6d;
} NameBoxLayout;

typedef struct NameService {
  char pad00[0x1320];
  char sub[1];
} NameService;

typedef struct NameBoxInfo {
  char pad00[0x3c];
  u32 unk3c;
} NameBoxInfo;


#endif
