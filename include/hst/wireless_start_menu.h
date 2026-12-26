/* Wireless start menu object ("ad_hoc_01" layout: pick a room, make a room), shared by its two constructor builds. */
#ifndef HST_WIRELESS_START_MENU_H
#define HST_WIRELESS_START_MENU_H

#include "hst/adhoc_menu.h"
#include "hst/menu_page.h"

/* A page with a hand that points at its rows; the Sharing module has it at another address. */
#ifndef CURSOR_PAGE
#define CURSOR_PAGE M_00309380
#endif
struct CURSOR_PAGE : MENU_PAGE {
  unsigned char unk54;
  unsigned char unk55;
  char pad56[2];
  UiWidget *cursor;             /* 0x58 yubi_sel0 */
  CURSOR_PAGE() : unk54(0), unk55(0), cursor(0) {}
  virtual ~CURSOR_PAGE();
};

/* What the menu uses of a widget's virtual functions. */
struct WidgetView {
  virtual void w0();
  virtual void w1();
  virtual void w2();
  virtual void w3();
  virtual void SetColor(int color);
};

enum {
  WIRELESS_LINES = 6,           /* selectmenu0..5; line 0 of the table is unused */
  WIRELESS_SEL_TEXTS = 6,       /* sel_text10/11/20/21/30/31 */
  WIRELESS_ROOMS = 3
};

/* Court choice helper (constructed by FUN_00253440). */
struct CourtChoice {
  UiWidget *bg;                 /* 0x00 crbg0 */
  Item *type;                   /* 0x04 crtype0 */
  int typeValue;                /* 0x08 */
  Item *paraball[10];           /* 0x0c crparaball0..9 */
  char pad34[0x8c - 0x34];
  CourtChoice(int);
};

/* Item choice helper (constructed by FUN_00253630). */
struct GearChoice {
  int unk0;
  Item *bg0;                    /* 0x04 iromonobg0 */
  Item *bg1;                    /* 0x08 iromonobg1 */
  int bgValue;                  /* 0x0c */
  UiWidget *info0;              /* 0x10 iromonoinfo0 */
  UiWidget *info1;              /* 0x14 iromonoinfo1 */
  char pad18[0x6c - 0x18];
  Item *batsu;                  /* 0x6c iromonobatsu0 */
  GearChoice();
};

/* One line of the make-a-room table. */
struct WirelessLine {
  Item *item;                   /* 0x00 selectmenu%d */
  Item *arrowL;                 /* 0x04 yajirushi_l%d */
  Item *arrowR;                 /* 0x08 yajirushi_r%d */
  Item *noSel;                  /* 0x0c nosel%d */
  UiWidget *info;               /* 0x10 selectinfo%d */
  int kind;                     /* 0x14 */
  int value;                    /* 0x18 */
  CourtChoice *court;           /* 0x1c */
  GearChoice *gear;             /* 0x20 */
};

struct RoomRow {
  char pad0[0xf0];
  RoomRow();
  ~RoomRow();
};

struct WirelessStartMenu : CURSOR_PAGE {
  void *unk5c;                  /* 0x5c */
  char pad60[4];
  unsigned char unk64;
  unsigned char unk65;
  char pad66[0x6c - 0x66];
  Group *grpTitle;              /* 0x6c */
  Group *grpKeyAssign;          /* 0x70 */
  Group *grpSelectRoom;         /* 0x74 */
  Group *grpMakeRoom;           /* 0x78 */
  Item *endBg;                  /* 0x7c */
  Item *endInfo;                /* 0x80 */
  int endBgValue;               /* 0x84 */
  Item *gearButton;             /* 0x88 iromono_btn0 */
  Item *gearAssign;             /* 0x8c iromono_assign0 */
  Item *rangerL0;               /* 0x90 */
  Item *rangerL1;
  Item *rangerR0;
  Item *rangerR1;
  short rangerL0Value;          /* 0xa0 */
  short rangerL1Value;
  short rangerR0Value;
  short rangerR1Value;
  int rangerBase;               /* 0xa8 */
  UiWidget *selText[WIRELESS_SEL_TEXTS]; /* 0xac */
  UiWidget *saveName;           /* 0xc4 */
  WirelessLine lines[WIRELESS_LINES + 1]; /* 0xc8 */
  CourtChoice court;            /* 0x1c4 */
  GearChoice gear;              /* 0x250 */
  Item *title;                  /* 0x2c0 title0 */
  int titleValue;               /* 0x2c4 */
  char pad2c8[0x2f0 - 0x2c8];
  RoomRow rooms[WIRELESS_ROOMS]; /* 0x2f0 */
  char pad5c0[0x5d0 - 0x5c0];
  int unk5d0;
  WirelessStartMenu();
  virtual ~WirelessStartMenu();
};

#endif
