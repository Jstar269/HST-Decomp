/* List screen object with a 16-row window cursor (row, first visible index) and the fields that drive it. */
#ifndef HST_SCROLL_LIST_OBJ_H
#define HST_SCROLL_LIST_OBJ_H

#define SCROLL_LIST_ROWS 16 /* visible rows in the window */

struct PaneItem;

typedef struct ScrollItem {
  int id;                /* 0x00 */
  char pad04[4];
  unsigned char skipped; /* 0x08 the cursor steps over it; drawn without a face */
  char pad09;
  unsigned char hidden;  /* 0x0a drawn with the "unknown" face */
} ScrollItem;

/* Panes of one player's picked entry. */
typedef struct ScrollPickPanes {
  struct PaneItem *mark; /* 0x00 */
  struct PaneItem *unk04;
  struct PaneItem *unk08;
} ScrollPickPanes;

typedef struct ScrollListObj {
  char pad00[0x110];
  struct PaneItem *mark;                      /* 0x110 */
  char pad114[0x120 - 0x114];
  ScrollPickPanes picks[2];                   /* 0x120 indexed by FUN_00250cc4 */
  char pad138[0x140 - 0x138];
  struct PaneItem *frames[SCROLL_LIST_ROWS];  /* 0x140 */
  struct PaneItem *faces[SCROLL_LIST_ROWS];   /* 0x180 */
  char pad1c0[0x1d4 - 0x1c0];
  void *cursor;                               /* 0x1d4 selection cursor */
  char pad1d8[0x2f8 - 0x1d8];
  int kind;      /* 0x2f8 selects which of the two index sources applies (4 or 6 picks unk300) */
  int unk2fc;    /* 0x2fc */
  int unk300;    /* 0x300 */
  int unk304;    /* 0x304 */
  int count;     /* 0x308 number of list entries */
  char pad30c[0x319 - 0x30c];
  unsigned char moreAbove; /* 0x319 */
  unsigned char moreBelow; /* 0x31a */
  char pad31b;
  int unk31c;    /* 0x31c */
  int unk320;    /* 0x320 */
  char pad324[0x350 - 0x324];
  ScrollItem **items; /* 0x350 */
  int items_cnt; /* 0x354 */
  char pad358[4];
  int row;       /* 0x35c cursor row inside the window */
  int unk360;    /* 0x360 */
  int top;       /* 0x364 first visible index */
#ifdef __cplusplus
  ScrollItem *At(int i) const { return items[i]; }
#endif
} ScrollListObj;

#endif
