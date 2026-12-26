/* HSTMATCH module=hstp_trans_main.prx start=0x002a4f98 end=0x002a5030 symbol=FUN_002a4f98 lang=c99 */
/* Clone of src/eboot/tracks_reached_0029398c.c: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of FUN_002665dc.c from the same module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/FUN_002665dc.c. */
#include "hst/mover.h"

typedef struct MoverHolder {
    char pad00[0x78];
    MoverBody *body;
} MoverHolder;

static inline unsigned char CheckTracks(MoverBody *body)
{
    int i;
    for (i = body->first; i <= body->last; i++) {
        MoverRef *ref = body->tracks[i].ref;
        float limit;
        if (ref) { limit = ref->data->limit; } else { limit = 0.0f; }
        if (body->tracks[i].value < limit) {
            return 0;
        }
    }
    return 1;
}

unsigned char FUN_002a4f98(MoverHolder *self)
{
    MoverBody *body = self->body;
    unsigned char r = (body != 0) ^ 1;
    if (!r) {
        r = CheckTracks(body);
    }
    return r;
}
