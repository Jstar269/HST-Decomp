/* HSTMATCH module=EBOOT.BIN start=0x0029398c end=0x00293a24 symbol=FUN_0029398c lang=c99 */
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

unsigned char FUN_0029398c(MoverHolder *self)
{
    MoverBody *body = self->body;
    unsigned char r = (body != 0) ^ 1;
    if (!r) {
        r = CheckTracks(body);
    }
    return r;
}
