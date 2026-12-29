/* HSTMATCH module=hstp_trans_main.prx start=0x002a4f98 end=0x002a5030 symbol=FUN_002a4f98 lang=c++ */
/* Clone of src/eboot/tracks_reached_0029398c.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with the getter LastTrack() of hst/mover.h, no volatile; exact match verified; names and types await human review. */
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
extern "C" bool FUN_002a4f98(MoverHolder *self)
{
    MoverBody *body = self->body;
    return !body || AllDone(body);
}
