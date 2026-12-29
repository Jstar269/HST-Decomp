/* HSTMATCH module=EBOOT.BIN start=0x001cdcdc end=0x001cdd0c symbol=FUN_001cdcdc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read the indexed motion from the track array; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

int FUN_001cdcdc(TrackOwner *self,int i)
{
  TrackController *base = self->controller;
  if (!base) return -1;
  return base->tracks[i].motion;
}
