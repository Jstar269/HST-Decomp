/* Sprite object drawn from a grid of square cells in a texture; shared by its show/hide/update/draw sources. */
#ifndef HST_CELL_SPRITE_H
#define HST_CELL_SPRITE_H

#define CELL_SIZE 64 /* edge of one texture cell */

typedef struct SpriteState {
  char pad00[0x60];
  float x;                 /* 0x60 */
  float y;                 /* 0x64 */
  char pad68[0x78 - 0x68];
  float unk78;             /* 0x78 */
} SpriteState;

typedef struct SpriteTexture {
  char pad00[8];
  int unk08;               /* 0x08 divided by CELL_SIZE to get cells per row */
} SpriteTexture;

typedef struct CellSprite {
  char pad00[0x54];
  unsigned char hidden;    /* 0x54 */
  char pad55[0x5c - 0x55];
  int kind;                /* 0x5c kind of the item shown (0..16) */
  int id;                  /* 0x60 number of the item */
  int unk64;               /* 0x64 */
  SpriteState *state[2];   /* 0x68 */
  struct PaneItem *item;   /* 0x70 */
  struct PaneItem *kindItem; /* 0x74 picture with the kind of the item */
  unsigned int *color;     /* 0x78 packed colour written by the draw source */
  struct PaneItem *picture[12]; /* 0x7c pictures of the small form, one for each kind */
  char padac[0xb8 - 0xac];
  SpriteTexture *texture;  /* 0xb8 */
  void *part;              /* 0xbc object with virtual slots */
  struct EaseTarget *target; /* 0xc0 */
  struct PictureSet *part3[3]; /* 0xc4 pictures of heads, bodies and accessories */
  int gaugeHandle;         /* 0xd0 */
  int group;               /* 0xd4 number of the picture (and texture) in its set */
  int cell;                /* 0xd8 index of the cell to draw */
  unsigned char unkdc;     /* 0xdc waits for the start button */
  unsigned char small;     /* 0xdd uses the pictures of the layout, not a texture */
  char padde[2];
  float x;                 /* 0xe0 */
  float y;                 /* 0xe4 */
} CellSprite;

#endif
