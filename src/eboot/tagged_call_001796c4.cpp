/* HSTMATCH module=EBOOT.BIN start=0x001796c4 end=0x00179700 symbol=FUN_001796c4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the function pointer, the flag and the outfit are members of the shared menu type; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

/* The outfit of a costume: the saved one when the costume is the current one, else what the getter gives. */
extern "C" void *FUN_001796c4(CharacterMenu *self, int costume, int current, int id)
{
  if (self->outfitSaved && costume == current) {
    return self->outfit;
  }
  return self->GetOutfit(id, costume);
}
