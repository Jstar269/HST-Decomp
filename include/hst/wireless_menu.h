/* The wireless menu ("ad_hoc_00" layout: what to do in the lobby, the player's rank and rating). C++ only. */
#ifndef HST_WIRELESS_MENU_H
#define HST_WIRELESS_MENU_H

#include "hst/wireless_start_menu.h"

enum { WIRELESS_MENU_ITEMS = 6, WIRELESS_MENU_MODES = 11 };

struct WirelessMenu : CURSOR_PAGE {
  int mode;                     /* 0x5c */
  int selected[WIRELESS_MENU_MODES]; /* 0x60 chosen item of each mode, -1 for none */
  int counter;                  /* 0x8c */
  Group *grpTitle;              /* 0x90 */
  Group *grpMenu;               /* 0x94 minteni01 */
  Group *grpSubMenu;            /* 0x98 minteni02 */
  Item *item[WIRELESS_MENU_ITEMS]; /* 0x9c */
  short middleX[WIRELESS_MENU_ITEMS]; /* 0xb4 */
  short middleY[WIRELESS_MENU_ITEMS]; /* 0xc0 */
  float size[WIRELESS_MENU_ITEMS]; /* 0xcc */
  char rate[0x10];              /* 0xe4 rating as text */
  Item *rank;                   /* 0xf4 picture of the rank */
  Item *rankBg;                 /* 0xf8 */
  int rankFrame;                /* 0xfc picture of the lowest rank */
  UiWidget *regulation;         /* 0x100 shows the rating */
  WirelessMenu();
  virtual ~WirelessMenu();
};

#endif
