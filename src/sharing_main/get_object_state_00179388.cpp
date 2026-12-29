/* HSTMATCH module=hstp_trans_main.prx start=0x00179388 end=0x0017940c symbol=FUN_00179388 lang=c++ */
/* Reconstruction by an AI agent: clone of the source of get_object_state_0016d110.cpp in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the ability getter is a member of the shared menu type, and the id is passed on to it; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py candidate FUN_00179388) corrected by an AI agent: integer-first callee prototype and inverted ( != 0 ) conditions; readability pass; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

struct Shop;

extern "C" {
extern CharacterMenu *DAT_003ea858;
extern Shop *DAT_003f3aac;
int FUN_0025df78(Shop *shop, float level);
int FUN_0025e0c0(Shop *shop, int kind, int index);
}

/* Returns 4, 3 or 2 depending on whether the lookup succeeds for kind 0xf, then for kind 4, then for neither. */
extern "C" int FUN_00179388(int id)
{
  int index = FUN_0025df78(DAT_003f3aac, DAT_003ea858->GetAbility(id)->level);
  int state;

  if (FUN_0025e0c0(DAT_003f3aac, 0xf, index)) {
    state = 4;
  } else if (FUN_0025e0c0(DAT_003f3aac, 4, index)) {
    state = 3;
  } else {
    state = 2;
  }
  return state;
}
