/* HSTMATCH module=EBOOT.BIN start=0x00049f20 end=0x00049fbc symbol=FUN_00049f20 lang=c++ */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): select the last vector of the indexed matrix; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

struct Inner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Mat4 *v4();
    char pad0[132];
    float scale;
};

struct Outer
{
    Inner *inner;
    int pad04;
    int state;
    int pad0c;
    int index;
};

extern "C" void FUN_00022498(Float4 *out, const Float4 *a, float s);

extern "C" int FUN_00049f20(Outer *self, Float4 *out)
{
    if (self->state >= 0)
    {
        Mat4 *base = self->inner->v4();
        Float4 *src = &base[self->index].row[3];
        out->x = src->x;
        out->y = src->y;
        out->z = src->z;
        out->w = src->w;
        FUN_00022498(out, out, self->inner->scale);
        out->w = 1.0f;
        return 1;
    }
    return 0;
}
