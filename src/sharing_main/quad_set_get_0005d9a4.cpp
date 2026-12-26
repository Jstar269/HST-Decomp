/* HSTMATCH module=hstp_trans_main.prx start=0x0005d9a4 end=0x0005da74 symbol=FUN_0005d9a4 lang=c++ */
/* Reconstruction by an AI agent: port of quad_set_get_0005cc18.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/quad_set.h"

extern "C" {
extern const char DAT_00376d3c[];
extern const char DAT_00376d68[];
extern const char DAT_00376d84[];
void FUN_0005d4d0(const char *, ...);
}

static inline Float4 operator-(const Float4 &v)
{
    Float4 r;
    r.w = -v.w;
    r.z = -v.z;
    r.y = -v.y;
    r.x = -v.x;
    return r;
}

extern "C" void FUN_0005d9a4(QuadSet *self, unsigned int idx, Float4 *out, Float4 *outSecond)
{
    if (!(idx < 2)) {
        FUN_0005d4d0(DAT_00376d3c, DAT_00376d68, DAT_00376d84, 550);
        for (;;) {
        }
    }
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
