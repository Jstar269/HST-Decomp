/* Global state object returned by FUN_0019d474 (only the fields the menu-state sources read). */
#ifndef HST_GAME_STATE_H
#define HST_GAME_STATE_H

#include "hst/inp_panes.h"
#include "hst/types.h"

typedef struct ItemList {
  int unk0;
  u32 count; /* number of rows */
} ItemList;

typedef struct MenuPosition {
    int x;
    int y;
} MenuPosition;

typedef struct GameState {
  char pad000[0xf0];
  void *(*query)(void); /* 0xf0 */
  char pad0f4[0x28];
  u8 unk11c;
  char pad11d[0x2c4 - 0x11d];
  int characterCursor; /* 0x2c4 */
  char pad2c8[0x14];
  int cursor;        /* 0x2dc index of the highlighted row */
  char pad2e0[0x38];
  MenuPosition position; /* 0x318 */
  char pad320[0x40];
  ItemList items;    /* 0x360 row list; its count bounds the row loops */
  char pad368[0x39];
  u8 unk3a1;         /* 0x3a1 selects which of two handlers to run */
} GameState;

/* A layout item kept by a menu panel. */
typedef struct MenuPart {
  PaneItem *item;
  int unk04[4];
#ifdef __cplusplus
  /* Shows image `n` of the item's range. */
  void SetFrame(int n) { item->unk24 = item->unk28 + n; }
#endif
} MenuPart;          /* size 0x14 */

#define MENU_PART_COUNT 106
#define MENU_PART_ROW 99 /* part of the first list row */

/* Marker of a row or of a range of rows. */
#ifdef __cplusplus
struct MenuCursor {
  virtual void v0();
  virtual void Hide(int off);
};
#endif

/* Panel of the match menu. */
typedef struct MenuPanel {
  char pad000[0x24];
  MenuPart part[MENU_PART_COUNT]; /* 0x024 */
  char pad86c[0x914 - 0x86c];
  struct MenuCursor *cursor; /* 0x914 */
} MenuPanel;

/* Menu state object that works on the panel. */
typedef struct MenuPanelState {
  char pad00[0xc];
  MenuPanel *panel;  /* 0x0c */
} MenuPanelState;

#define RULE_PART_COUNT 49

/* Panel of the rule page. */
typedef struct RulePanel {
  char pad000[0x20];
  MenuPart part[RULE_PART_COUNT]; /* 0x020 */
} RulePanel;

#endif
