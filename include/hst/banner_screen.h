/* Banner menu screen: 27 banner objects, two helper objects and a 2 x 11 grid of icon handles. */
#ifndef HST_BANNER_SCREEN_H
#define HST_BANNER_SCREEN_H

#define BANNER_COUNT 27 /* entries in the banner table */
#define ICON_ROWS 2     /* icon sets */
#define ICON_COLS 11    /* icons per set */

typedef struct BannerScreen {
  char pad00[0x3c];
  void *unk3c;                              /* 0x3c owned helper, released with a deleting destructor */
  void *unk40;                              /* 0x40 owned helper, released with a deleting destructor */
  char pad44[4];
  struct Banner *banners[BANNER_COUNT];     /* 0x48 owned, deleted through their virtual destructor */
  unsigned char active[BANNER_COUNT];       /* 0xb4 one activity byte per banner */
  char padcf[0xf0 - 0xcf];
  unsigned char unkf0;                      /* 0xf0 */
  unsigned char unkf1;                      /* 0xf1 */
  unsigned char unkf2;                      /* 0xf2 */
  char padf3;
  int unkf4[4];                             /* 0xf4 */
  int unk104[4][2][ICON_COLS];              /* 0x104 */
  char pad264[0x270 - 0x264];
  void *icons[ICON_ROWS][ICON_COLS];        /* 0x270 */
  unsigned char unk2c8;                     /* 0x2c8 */
  unsigned char unk2c9;                     /* 0x2c9 */
  unsigned char unk2ca;                     /* 0x2ca */
  char pad2cb[0x2d4 - 0x2cb];
  int claimedSide;                          /* 0x2d4 side that owns the action pair, -1 for none */
  int priority;                             /* 0x2d8 */
  unsigned char unk2dc;                     /* 0x2dc */
  char pad2dd[3];
  char events[0x18];                        /* 0x2e0 deque of events */
  char items[0x18];                         /* 0x2f8 deque of items */
  unsigned char unk310[2];                  /* 0x310 */
  char pad312[2];
  int action[2];                            /* 0x314 banner shown for each side, 27 for none */
} BannerScreen;

#endif
