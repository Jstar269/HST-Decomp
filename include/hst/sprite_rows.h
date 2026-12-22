/* Sprite row table owned by a sprite object. */
#ifndef HST_SPRITE_ROWS_H
#define HST_SPRITE_ROWS_H

typedef struct SpriteRow {
  short a; /* 0x0 */
  short b; /* 0x2 */
  short c; /* 0x4 */
  short d; /* 0x6 */
} SpriteRow;

typedef struct SpriteRowList {
  int count;        /* 0x0 */
  SpriteRow *rows;  /* 0x4 */
} SpriteRowList;

typedef struct SpriteRowOwner {
  char pad[8];
  unsigned short f8; /* 0x8 */
  char pad2[0x54 - 0xa];
  SpriteRowList *list; /* 0x54 */
} SpriteRowOwner;

#endif
