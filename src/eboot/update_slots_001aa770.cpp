/* HSTMATCH module=EBOOT.BIN start=0x001aa770 end=0x001aa850 symbol=FUN_001aa770 lang=c++ */
/* Clone of src/sharing_main/update_slots_001b7d3c.cpp (hstclone.py tag u5fr2e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): use the part array of the panel and its SetFrame; exact match verified; names and types await human review. */
#include "hst/game_state.h"

extern "C" {
void FUN_000ffb3c(PaneItem *, int);
GameState *FUN_0019d474(void);
}

#define PART_SCORE 28 /* first of the three parts of the score */

/* Shows the two numbers of the score, or hides its three parts when both are zero. */
extern "C" void FUN_001aa770(RulePanel *panel)
{
  FUN_0019d474();
  const MenuPosition &pos = FUN_0019d474()->position;
  MenuPart &first = panel->part[PART_SCORE];
  MenuPart &second = panel->part[PART_SCORE + 1];
  MenuPart &third = panel->part[PART_SCORE + 2];

  if (pos.x == 0 && pos.y == 0) {
    FUN_000ffb3c(first.item, 1);
    FUN_000ffb3c(second.item, 1);
    FUN_000ffb3c(third.item, 1);
    return;
  }

  FUN_000ffb3c(first.item, 0);
  first.SetFrame(pos.x);
  FUN_000ffb3c(second.item, 0);
  second.SetFrame(pos.y);
  FUN_000ffb3c(third.item, 0);
}
