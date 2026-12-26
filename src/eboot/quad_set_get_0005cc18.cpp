/* HSTMATCH module=EBOOT.BIN start=0x0005cc18 end=0x0005ccac symbol=FUN_0005cc18 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Reads slot idx of a quad set: the first quad (stored negated by the setters 0x5c7a4 and 0x5c854) is copied out and negated back, the second is copied out unchanged; either destination may be null. */
#include "hst/quad_set.h"

static inline Float4 operator-(const Float4 &v)
{
    Float4 r;
    r.w = -v.w;
    r.z = -v.z;
    r.y = -v.y;
    r.x = -v.x;
    return r;
}

extern "C" void FUN_0005cc18(QuadSet *self, unsigned int idx, Float4 *out, Float4 *outSecond)
{
    if (out != 0) {
        out->x = self->slots[idx].negated.x;
        out->y = self->slots[idx].negated.y;
        out->z = self->slots[idx].negated.z;
        out->w = self->slots[idx].negated.w;
        *out = -*out;
    }
    if (outSecond != 0) {
        outSecond->x = self->slots[idx].second.x;
        outSecond->y = self->slots[idx].second.y;
        outSecond->z = self->slots[idx].second.z;
        outSecond->w = self->slots[idx].second.w;
    }
}
