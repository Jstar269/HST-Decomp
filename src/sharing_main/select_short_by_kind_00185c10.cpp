/* HSTMATCH module=hstp_trans_main.prx start=0x00185c10 end=0x00185c54 symbol=FUN_00185c10 lang=c++ */
/* Clone of src/eboot/select_short_by_kind_0017951c.cpp (hstclone.py tag fm2od3): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the four parts are the outfit array of the shared menu type; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

/* One part of the saved outfit; 0 for any other kind. */
extern "C" unsigned short FUN_00185c10(CharacterMenu *self, int kind)
{
  unsigned short value = 0;
  unsigned short *parts = self->outfit;

  switch (kind) {
  case 0:
    value = parts[0];
    break;
  case 1:
    value = parts[1];
    break;
  case 2:
    value = parts[2];
    break;
  case 3:
    value = parts[3];
    break;
  case 4:
    break;
  }
  return value;
}
