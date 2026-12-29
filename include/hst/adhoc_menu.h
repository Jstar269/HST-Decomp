/* Ad-hoc (wireless) game-setup menu object: layout shared by its constructor, reset and sub-screen helpers. */
#ifndef HST_ADHOC_MENU_H
#define HST_ADHOC_MENU_H

#ifdef __cplusplus
#include "hst/menu_page.h"
#endif

typedef struct Group Group; /* named set of screen items, looked up with FUN_001026b8 */

/* Screen widget; only the fields the menu sets are named. */
typedef struct UiWidget {
#ifdef __cplusplus
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void SetColor(int color);
#else
  const void *vtbl;             /* 0x00 */
#endif
  char pad4[0xd8 - 4];
  int unkd8;                    /* 0xd8 */
  char paddc[0xf8 - 0xdc];
  void *unkf8;                  /* 0xf8 */
  short left;                   /* 0xfc place of the text */
  short top;
  short right;                  /* 0x100 */
  short bottom;
  char pad104[0x114 - 0x104];
  unsigned char unk114;         /* 0x114 */
  char pad115[0x138 - 0x115];
  int unk138;                   /* 0x138 */
  char pad13c[0x14c - 0x13c];
  unsigned char unk14c;         /* 0x14c */
} UiWidget;

/* Named item found in a group. */
typedef struct Item {
  int unk0;
  short value;                  /* 0x04 left edge */
  short top;                    /* 0x06 */
  short right;                  /* 0x08 */
  short bottom;                 /* 0x0a */
  char padc[0x20 - 0xc];
  UiWidget *widget;             /* 0x20 */
  int unk24;                    /* 0x24 */
  int unk28;                    /* 0x28 */
} Item;

/* Animated arrow helper (initialised by FUN_0027fed8). */
typedef struct ArrowAnim {
  int unk0;
  short unk4;
  short pad6;
  int unk8;
  unsigned char unkc;
  char padd[3];
} ArrowAnim;

enum {
  ADHOC_PARA_BALLS = 10,        /* crparaball0..9 */
  ADHOC_KOUMOKU = 3,            /* koumoku0..2 */
  ADHOC_MEMBERS = 4,            /* sankasyaname/rank/regulation 0..3 */
  ADHOC_ROOMNUMS = 4,           /* roomnum10/11/30/31 */
  ADHOC_NODATES = 8             /* nodate0..7 */
};

#ifdef __cplusplus

/* Base of the menus that point at a choice with a hand. */
struct AdhocPage : MENU_PAGE {
  unsigned char unk54;
  unsigned char unk55;
  char pad56[2];
  UiWidget *unk58;              /* 0x58 the hand */
  AdhocPage() : unk54(0), unk55(0), unk58(0) {}
  virtual ~AdhocPage();
};

/* Court of the room: its picture, its type and the ten squares of its parameters. */
struct AdhocCourt {
  UiWidget *picture;            /* 0x00 crbg0 */
  Item *type;                   /* 0x04 crtype0 */
  int typeValue;                /* 0x08 */
  Item *paraball[ADHOC_PARA_BALLS]; /* 0x0c crparaball0..9 */
  char pad34[0x8c - 0x34];
  AdhocCourt(int);
};

/* Gear that the room allows. */
struct AdhocGear {
  int options;                  /* 0x00 */
  Item *bg[2];                  /* 0x04 iromonobg0, 1 */
  int bgValue;                  /* 0x0c */
  UiWidget *info[2];            /* 0x10 iromonoinfo0, 1 */
  char pad18[0x6c - 0x18];
  AdhocGear();
};

struct AdhocArrow : ArrowAnim {
  AdhocArrow() { unk0 = 0; unk4 = 0; unk8 = 0; unkc = 0; }
};

/* The menu of the ad-hoc lobby; `Reset` and the other virtual functions are those of the page. */
struct AdhocMenu : AdhocPage {
  void *unk5c;                  /* 0x5c */
  char pad60[4];
  int unk64;
  Group *grpRoom;               /* 0x68 */
  Group *grpCourt;              /* 0x6c main group: court/match settings items */
  Group *grpItems;              /* 0x70 */
  Group *grpMembers;            /* 0x74 */
  Group *grpArrows;             /* 0x78 */
  UiWidget *unk7c;              /* title of the room */
  UiWidget *unk80;              /* comment */
  int unk84;
  AdhocCourt court;             /* 0x88 */
  Item *sankaNum;               /* 0x114 */
  int sankaNumValue;
  Item *shiaiType;              /* 0x11c */
  int shiaiTypeValue;
  Item *sdType;                 /* 0x124 */
  int sdTypeValue;
  Item *shiaiBg;                /* 0x12c */
  int shiaiBgValue;
  Item *rangerL0;               /* 0x134 */
  Item *rangerL1;
  Item *rangerR0;
  Item *rangerR1;
  short rangerL0Value;          /* 0x144 */
  short rangerL1Value;
  short rangerR0Value;
  short rangerR1Value;
  int rangerBase;               /* 0x14c */
  UiWidget *courtName;          /* 0x150 */
  Item *yajirushiL;             /* 0x154 */
  Item *yajirushiR;             /* 0x158 */
  AdhocArrow arrowL;            /* 0x15c */
  AdhocArrow arrowR;            /* 0x16c */
  UiWidget *koumoku[ADHOC_KOUMOKU]; /* 0x17c */
  char pad188[4];
  AdhocGear gear;               /* 0x18c */
  UiWidget *memberName[ADHOC_MEMBERS]; /* 0x1f8 */
  Item *rank[ADHOC_MEMBERS];    /* 0x208 */
  int rankValue;                /* 0x218 */
  UiWidget *regulation[ADHOC_MEMBERS]; /* 0x21c */
  char pad22c[0x38c - 0x22c];
  Item *roomnum[ADHOC_ROOMNUMS]; /* 0x38c */
  short roomnumValue[ADHOC_ROOMNUMS]; /* 0x39c */
  Item *nodate[ADHOC_NODATES];  /* 0x3a4 */
  Item *titleBg;                /* 0x3c4 */
  int unk3c8;
  AdhocMenu();
  virtual ~AdhocMenu();
};

#else

/* The same object for the C sources, which use only its first and last fields. */
typedef struct AdhocMenu {
  void *vtbl;                   /* 0x00 */
  char pad4[0x54 - 4];
  unsigned char unk54;
  unsigned char unk55;
  char pad56[2];
  UiWidget *unk58;              /* 0x58 */
  void *unk5c;                  /* 0x5c */
  char pad60[0x3c8 - 0x60];
  int unk3c8;
} AdhocMenu;

#endif

#endif
