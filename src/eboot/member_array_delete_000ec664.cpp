/* HSTMATCH module=EBOOT.BIN start=0x000ec664 end=0x000ec6c8 symbol=FUN_000ec664 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent (Codex, gpt-6.3-astra): deleted each owned footprint sprite and cleared its slot, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/footprint_mgr.h"

struct FootSprite { virtual ~FootSprite(); };

extern "C" void FUN_000ec664(FootprintMgr *self)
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
