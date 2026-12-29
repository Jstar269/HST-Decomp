/* HSTMATCH module=EBOOT.BIN start=0x001abd8c end=0x001abe98 symbol=FUN_001abd8c lang=c++ */
/* Clone of src/sharing_main/dispatch_val_001b93f4.cpp (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): read the mode from GameState. MATCH-PENDING matching idiom: column 0 sets `part` to 0 a second time; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

#include "hst/game_state.h"

extern "C" {
GameState *FUN_0019d474(void);
void FUN_001ab7e0(MenuPanel *, int, int);
void FUN_001aa9a8(MenuPanel *, int, int);
}

/* Fills page column `column` of the menu; game modes 0 and 4 have only the columns 0 and 2. */
extern "C" void FUN_001abd8c(MenuPanel *panel, int column)
{
  int part;
  u8 mode;

  mode = FUN_0019d474()->unk11c;
  switch (mode) {
  case 0:
  case 4: {
    int known = 1;
    part = 0;
    int page = column;
    if (column == 0) {
      part = 0;
    }
    else if (column == 2) {
      page = 3;
      part = 10;
    }
    else {
      known = 0;
    }
    if (!known) return;
    FUN_001ab7e0(panel, column, page);
    FUN_001aa9a8(panel, column, part);
    return;
  }
  default:
    part = 0;
    if (column == 0) {
      part = 20;
    }
    else if (column == 1) {
      part = 30;
    }
    else if (column == 2) {
      part = 40;
    }
    else if (column == 3) {
      part = 50;
    }
    FUN_001ab7e0(panel, column, column);
    FUN_001aa9a8(panel, column, part);
    break;
  }
}
