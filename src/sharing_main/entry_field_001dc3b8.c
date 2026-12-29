/* HSTMATCH module=hstp_trans_main.prx start=0x001dc3b8 end=0x001dc3e8 symbol=FUN_001dc3b8 lang=c99 */
/* Clone of src/eboot/entry_field_001cdcdc.c (hstclone.py tag c170007): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the indexed motion from the track array; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

int FUN_001dc3b8(TrackOwner *self,int i)
{
  TrackController *base = self->controller;
  if (!base) return -1;
  return base->tracks[i].motion;
}
