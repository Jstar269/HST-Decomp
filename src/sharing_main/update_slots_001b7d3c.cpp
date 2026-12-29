/* HSTMATCH module=hstp_trans_main.prx start=0x001b7d3c end=0x001b7e1c symbol=FUN_001b7d3c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): use the part array of the panel and its SetFrame; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" {
void FUN_00105470(PaneItem *, int);
GameState *FUN_001aa91c(void);
}

#define PART_SCORE 28 /* first of the three parts of the score */

/* Shows the two numbers of the score, or hides its three parts when both are zero. */
extern "C" void FUN_001b7d3c(RulePanel *panel)
{
  FUN_001aa91c();
  const MenuPosition &pos = FUN_001aa91c()->position;
  MenuPart &first = panel->part[PART_SCORE];
  MenuPart &second = panel->part[PART_SCORE + 1];
  MenuPart &third = panel->part[PART_SCORE + 2];

  if (pos.x == 0 && pos.y == 0) {
    FUN_00105470(first.item, 1);
    FUN_00105470(second.item, 1);
    FUN_00105470(third.item, 1);
    return;
  }

  FUN_00105470(first.item, 0);
  first.SetFrame(pos.x);
  FUN_00105470(second.item, 0);
  second.SetFrame(pos.y);
  FUN_00105470(third.item, 0);
}
