/* HSTMATCH module=hstp_trans_main.prx start=0x000f1c54 end=0x000f1cb8 symbol=FUN_000f1c54 lang=c++ */
/* Clone of src/eboot/member_array_delete_000ec664.cpp (hstclone.py tag c47) corrected by an AI agent (Codex, gpt-6.3-astra): deleted each owned footprint sprite and cleared its slot, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/footprint_mgr.h"

struct FootSprite { virtual ~FootSprite(); };

extern "C" void FUN_000f1c54(FootprintMgr *self)
{
  int i = 0;
  do {
    FootSprite *sprite = self->sprites[i];
    if (sprite != 0) {
      delete sprite;
      self->sprites[i] = 0;
    }
    ++i;
  } while (i < 6);
}
