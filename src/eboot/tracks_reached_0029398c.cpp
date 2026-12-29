/* HSTMATCH module=EBOOT.BIN start=0x0029398c end=0x00293a24 symbol=FUN_0029398c lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the getter LastTrack() of hst/mover.h, no volatile; exact match verified; names and types await human review. */
#include "hst/mover.h"

struct MoverHolder {
    char pad00[0x78];
    MoverBody *body;        /* 0x78 */
};

/* Whether every track of the body has reached its limit. */
static inline bool AllDone(MoverBody *body)
{
    for (int i = body->first; i <= body->LastTrack(); i++) {
        MoverRef *ref = body->tracks[i].ref;
        float limit;
        if (ref) { limit = ref->data->limit; } else { limit = 0.0f; }
        if (body->tracks[i].value < limit) {
            return false;
        }
    }
    return true;
}

/* Whether there is nothing left to play: no body, or a body whose tracks are all done. */
extern "C" bool FUN_0029398c(MoverHolder *self)
{
    MoverBody *body = self->body;
    return !body || AllDone(body);
}
