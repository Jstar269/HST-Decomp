/* HSTMATCH module=hstp_trans_main.prx start=0x00185db8 end=0x00185df4 symbol=FUN_00185db8 lang=c++ */
/* Clone of src/eboot/tagged_call_001796c4.cpp (hstclone.py tag dsn8b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the function pointer, the flag and the outfit are members of the shared menu type; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

/* The outfit of a costume: the saved one when the costume is the current one, else what the getter gives. */
extern "C" void *FUN_00185db8(CharacterMenu *self, int costume, int current, int id)
{
  if (self->outfitSaved && costume == current) {
    return self->outfit;
  }
  return self->GetOutfit(id, costume);
}
