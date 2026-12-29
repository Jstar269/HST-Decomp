/* HSTMATCH module=hstp_trans_main.prx start=0x002774e4 end=0x00277564 symbol=FUN_002774e4 lang=c++ */
/* Clone of src/eboot/FUN_002665dc.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the getter LastTrack() of hst/mover.h, no volatile and no byte offsets; exact match verified; names and types await human review. */
#include "hst/mover.h"

/* Returns 1 when every track of the body, first..last, has reached its limit, else 0. */
extern "C" int FUN_002774e4(Mover *self)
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
