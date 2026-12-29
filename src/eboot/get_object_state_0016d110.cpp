/* HSTMATCH module=EBOOT.BIN start=0x0016d110 end=0x0016d194 symbol=FUN_0016d110 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the ability getter is a member of the shared menu type, and the id is passed on to it; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py candidate FUN_0016d110) corrected by an AI agent: integer-first callee prototype and inverted ( != 0 ) conditions; readability pass; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

struct Shop;

extern "C" {
extern CharacterMenu *DAT_00341518;
extern Shop *DAT_0034a77c;
int FUN_0024dd40(Shop *shop, float level);
int FUN_0024de88(Shop *shop, int kind, int index);
}

/* Returns 4, 3 or 2 depending on whether the lookup succeeds for kind 0xf, then for kind 4, then for neither. */
extern "C" int FUN_0016d110(int id)
{
  int index = FUN_0024dd40(DAT_0034a77c, DAT_00341518->GetAbility(id)->level);
  int state;

  if (FUN_0024de88(DAT_0034a77c, 0xf, index)) {
    state = 4;
  } else if (FUN_0024de88(DAT_0034a77c, 4, index)) {
    state = 3;
  } else {
    state = 2;
  }
  return state;
}
