/* HSTMATCH module=EBOOT.BIN start=0x002665dc end=0x0026665c symbol=FUN_002665dc lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the getter LastTrack() of hst/mover.h, no volatile and no byte offsets; exact match verified; names and types await human review. */
#include "hst/mover.h"

/* Returns 1 when every track of the body, first..last, has reached its limit, else 0. */
extern "C" int FUN_002665dc(Mover *self)
{
  MoverBody *body = self->body;
  for (int i = body->first; i <= body->LastTrack(); i++) {
    MoverRef *ref = body->tracks[i].ref;
    float limit;
    if (ref) { limit = ref->data->limit; } else { limit = 0.0f; }
    if (body->tracks[i].value < limit) return 0;
  }
  return 1;
}
