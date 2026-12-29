/* HSTMATCH module=hstp_trans_main.prx start=0x001b93f4 end=0x001b9500 symbol=FUN_001b93f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): read the mode from GameState. MATCH-PENDING matching idiom: column 0 sets `part` to 0 a second time; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

#include "hst/game_state.h"

extern "C" {
GameState *FUN_001aa91c(void);
void FUN_001b8e10(MenuPanel *, int, int);
void FUN_001b7f74(MenuPanel *, int, int);
}

/* Fills page column `column` of the menu; game modes 0 and 4 have only the columns 0 and 2. */
extern "C" void FUN_001b93f4(MenuPanel *panel, int column)
{
  int part;
  u8 mode;

  mode = FUN_001aa91c()->unk11c;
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
    FUN_001b8e10(panel, column, page);
    FUN_001b7f74(panel, column, part);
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
    FUN_001b8e10(panel, column, column);
    FUN_001b7f74(panel, column, part);
    break;
  }
}
