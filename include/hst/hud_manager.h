/* HUD manager ("Inpane" scene) as its constructor builds it: the owned pane objects, two sprite helpers and the gauge/entry tables. */
#ifndef HST_HUD_MANAGER_H
#define HST_HUD_MANAGER_H

#include "hst/types.h"
#include "hst/inp_panes.h"

#define HUD_MANAGER_GAUGES 11

#ifdef __cplusplus
/* Panes made by the 0xee000-0xf7000 constructors, each sized as the constructor's allocation. The hidden flag is the PaneBase byte at 0x54. */
struct HudPane58 : PaneBase { char pad58[0xa4 - 0x58]; };
struct HudPane5c : PaneBase { char pad58[0x94 - 0x58]; };
struct HudPane60 : PaneBase { char pad58[0x74 - 0x58]; };
struct HudPane64 : PaneBase { char pad58[0xc8 - 0x58]; };
struct HudPane68 : PaneBase {
  char pad58[0x94 - 0x58];
  int unk94;                           /* 0x94 */
};

/* Main pane (constructor 0xf31e0, 0x220 bytes): virtual slot 1 starts it; it owns the first gauge sources. */
struct HudSubPane {
  char pad00[0x58];
  void *src58;                         /* 0x58 */
  void *src5c;                         /* 0x5c */
};
/* The two digits of one side's points, each with a shadow. */
struct HudMainPoint {
  PaneItem *shadow[2];                 /* 0x00 */
  PaneItem *digit[2];                  /* 0x08 */
};
struct HudMainPane {
  HudMainPane(int unk);                /* 0xf31e0 */
  virtual void slot0();
  virtual void Start();                /* slot 1 */
  char pad04[0x54];
  void *src58;                         /* 0x58 */
  void *src5c;                         /* 0x5c */
  void *src60;                         /* 0x60 */
  void *src64;                         /* 0x64 */
  char pad68[0x120 - 0x68];
  HudMainPoint point[2];               /* 0x120 */
  u32 *color140[2];                    /* 0x140 */
  u32 *color148[2];                    /* 0x148 */
  char pad150[0x1b8 - 0x150];
  HudSubPane *sub1b8;                  /* 0x1b8 */
  char pad1bc[0x1c4 - 0x1bc];
  int unk1c4;                          /* 0x1c4 */
  float unk1c8;                        /* 0x1c8 */
  char pad1cc[0x1e0 - 0x1cc];
  int pointFrame[2][2];                /* 0x1e0 frames of the two digits */
  char pad1f0[0x220 - 0x1f0];
};

struct HudPane6c { char pad[0xb8]; };
struct HudPane70 { char pad[0x98]; };
struct HudBank {
  char pad00[0x54];
  void *unk54;                         /* 0x54 */
  char pad58[0x88 - 0x58];
};
struct HudPane78 { char pad[0xa8]; };
struct HudPane84 { char pad[0xa4]; };
struct HudPane88 { char pad[0x4a0]; };
struct HudPane8c { char pad[0x880]; };
struct HudPane90 { char pad[0x880]; };
struct HudPane94 { char pad[0x20]; };

/* Sprite helper (0x48-byte object with a layout file, constructor 0x50fc0). */
struct HudSprite { char pad[0x48]; };

/* 12-byte sprite holders at 0x7c and 0x80. */
struct HudSpriteA {
  unsigned char on;                    /* 0x0 */
  unsigned char flag;                  /* 0x1 */
  char pad02[2];
  int unk4;                            /* 0x4 */
  HudSprite *sprite;                   /* 0x8 */
};
struct HudSpriteB {
  unsigned char on;                    /* 0x0 */
  unsigned char flag;                  /* 0x1 */
  char pad02[2];
  HudSprite *sprite;                   /* 0x4 */
  float unk8;                          /* 0x8 */
};

struct HudPoint {
  float x, y, z;
};

struct HudManager {
  void *vtbl;                          /* 0x00 */
  char pad04[0x50];
  HudMainPane *main;                   /* 0x54 */
  HudPane58 *pane58;                   /* 0x58 */
  HudPane5c *pane5c;                   /* 0x5c */
  HudPane60 *pane60;                   /* 0x60 */
  HudPane64 *pane64;                   /* 0x64 */
  HudPane68 *pane68;                   /* 0x68 */
  HudPane6c *pane6c;                   /* 0x6c */
  HudPane70 *pane70;                   /* 0x70 */
  HudBank *pane74;                     /* 0x74 */
  HudPane78 *pane78;                   /* 0x78 */
  HudSpriteA *spriteA;                 /* 0x7c */
  HudSpriteB *spriteB;                 /* 0x80 */
  HudPane84 *pane84;                   /* 0x84 */
  HudPane88 *pane88;                   /* 0x88 */
  HudPane8c *pane8c;                   /* 0x8c */
  HudPane90 *pane90;                   /* 0x90 */
  HudPane94 *pane94;                   /* 0x94 */
  int *pane98;                         /* 0x98 */
  void *gauge[HUD_MANAGER_GAUGES];     /* 0x9c */
  HudPoint entry[HUD_MANAGER_GAUGES];  /* 0xc8 */
  int unk14c;                          /* 0x14c */
  char pad150[4];
  unsigned char unk154;                /* 0x154 */
  unsigned char unk155;                /* 0x155 */
  unsigned char unk156;                /* 0x156 selects which of the two pane constructors runs */
};
#endif

#endif
