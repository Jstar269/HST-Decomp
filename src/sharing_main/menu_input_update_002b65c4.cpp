/* HSTMATCH module=hstp_trans_main.prx start=0x002b65c4 end=0x002b69a8 symbol=FUN_002b65c4 lang=c++ */
/* Clone of src/eboot/menu_input_update_002a6e34.cpp (hstclone.py tag clean-pilot-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Scrolling list menu input: four button polls (up, down, left, right) move the cursor/scroll window of a 38-row page; mode 0 handles all four buttons (up/down step by two rows), mode 1 only left/right. As written here: a switch (case 0, case 1) on the mode; if/else-if chains over the buttons; cursor/scroll updates written as relative member updates (m->cursor = m->cursor + 2; ... m->cursor = m->cursor - 1) so the stored value is reused from a register; 'x >= limit' (not 'limit <= x') gives slt v1 instead of at; the final loop runs over the items and their name rows by index. */
#include "hst/pad_buttons.h"

#define ROW_COUNT 38      /* rows in the page */
#define VISIBLE_ROWS 12   /* rows shown at once; the cursor moves inside this window */

/* Pad masks for the other two directions (left and right come from pad_buttons.h). */
enum { MENU_PAD_UP = 0x10, MENU_PAD_DOWN = 0x40 };

struct Item {
  char pad[0xf8];
  char *name;
  char pad_fc[0x3c];
  int flag;
};
struct Row {
  unsigned char flag;
  char name[127];
};
struct Menu {
  char pad0[0x290];
  Item *items[ROW_COUNT];
  char pad_328[0x38];
  Row rows[ROW_COUNT];
  char pad_1660[4];
  int mode;
  int cursor;
  int scroll;
  int total;
  int sel;
  int up_poll, down_poll, left_poll, right_poll;
};

/* Global data block; only the history list inside it is used here. */
struct DataBlock {
  char pad00[0x87128];
  char history[4];  /* 0x87128 first bytes of the list */
};

extern "C" {
extern DataBlock *DAT_003ea8e8;
bool FUN_0020c850(int *, int, int);
int FUN_002beb30(char *);
void FUN_002b6adc(Menu *);
void FUN_002b69a8(Menu *, int);
void FUN_00113a50();

void FUN_002b65c4(Menu *menu)
{
  bool up = FUN_0020c850(&menu->up_poll, MENU_PAD_UP, 0x300);
  bool down = FUN_0020c850(&menu->down_poll, MENU_PAD_DOWN, 0x300);
  bool left = FUN_0020c850(&menu->left_poll, PAD_LEFT, 0x300);
  bool right = FUN_0020c850(&menu->right_poll, PAD_RIGHT, 0x300);
  int scroll0 = menu->scroll;
  int cursor0 = menu->cursor;
  int limit = FUN_002beb30(DAT_003ea8e8->history);
  if (menu->rows[0].flag == 0) {
    return;
  }
  switch (menu->mode) {
  case 0:
    if (up) {
      if (menu->cursor < 2) {
        if (menu->scroll >= 2) {
          menu->scroll = menu->scroll - 2;
        }
      } else {
        menu->cursor = menu->cursor - 2;
      }
    } else if (down) {
      if (menu->cursor >= VISIBLE_ROWS - 2) {
        int v = menu->scroll;
        if (v < menu->total - VISIBLE_ROWS) {
          menu->scroll = v + 2;
          int n = menu->cursor + menu->scroll;
          if (limit == n) {
            menu->cursor = menu->cursor - 1;
          } else if (limit < n) {
            menu->scroll = menu->scroll - 2;
          }
        }
      } else {
        menu->cursor = menu->cursor + 2;
        int n = menu->cursor + menu->scroll;
        if (limit == n) {
          menu->cursor = menu->cursor - 1;
        } else if (limit < n) {
          menu->cursor = menu->cursor - 2;
        }
      }
    } else if (left) {
      if (menu->cursor < 1) {
        if (menu->scroll >= 2) {
          menu->scroll = menu->scroll - 2;
          menu->cursor = menu->cursor + 1;
        }
      } else {
        menu->cursor = menu->cursor - 1;
      }
    } else if (right) {
      if (menu->cursor >= VISIBLE_ROWS - 1) {
        if (menu->scroll < menu->total - VISIBLE_ROWS) {
          menu->scroll = menu->scroll + 2;
          menu->cursor = menu->cursor - 1;
          if (menu->cursor + menu->scroll >= limit) {
            menu->scroll = menu->scroll - 2;
            menu->cursor = menu->cursor + 1;
          }
        }
      } else {
        menu->cursor = menu->cursor + 1;
        if (menu->cursor + menu->scroll >= limit) {
          menu->cursor = menu->cursor - 1;
        }
      }
    }
    menu->sel = menu->cursor;
    if (menu->scroll == scroll0) {
      return;
    }
    FUN_002b6adc(menu);
    for (int i = 0; i < ROW_COUNT; i++) {
      Item *it = menu->items[i];
      it->name = menu->rows[i].name;
      it->flag = 1;
      FUN_00113a50();
    }
    break;
  case 1:
    if (left) {
      if (menu->cursor < 1) {
        if (menu->scroll >= 2) {
          menu->scroll = menu->scroll - 2;
          menu->cursor = menu->cursor + 1;
        }
      } else {
        menu->cursor = menu->cursor - 1;
      }
    } else if (right) {
      if (menu->cursor >= VISIBLE_ROWS - 1) {
        if (menu->scroll < menu->total - VISIBLE_ROWS) {
          menu->scroll = menu->scroll + 2;
          menu->cursor = menu->cursor - 1;
          if (menu->cursor + menu->scroll >= limit) {
            menu->scroll = menu->scroll - 2;
            menu->cursor = menu->cursor + 1;
          }
        }
      } else {
        menu->cursor = menu->cursor + 1;
        if (menu->cursor + menu->scroll >= limit) {
          menu->cursor = menu->cursor - 1;
        }
      }
    }
    menu->sel = menu->cursor;
    if (cursor0 != menu->cursor) {
      FUN_002b69a8(menu, menu->mode);
    }
    break;
  }
}
}
