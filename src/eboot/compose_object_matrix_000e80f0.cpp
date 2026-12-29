/* HSTMATCH module=EBOOT.BIN start=0x000e80f0 end=0x000e82c0 symbol=FUN_000e80f0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): used the shared spin object layout to compose the scaled rotation; exact match verified; names and types await human review. */
#include "hst/spin_obj.h"

extern int DAT_002bc410;
extern "C" {
void FUN_0001d998(SpinMat4 *, SpinVec4 *);
void FUN_0004d320(SpinMat4 *, int *, float);
void FUN_00022570(void *, void *, void *);
void FUN_000e82c0(SpinObj *, SpinMat4 *);
}

/* Builds the object's world matrix: rotation by its angle times a translation to its position, with the stored matrix scaled. */
extern "C" void FUN_000e80f0(SpinObj *self)
{
    if (self->timer >= 0.0f) {
        SpinMat4 b;
        SpinMat4 m;
        SpinVec4 v;
        SpinMat4 a;
        v.x = self->px;
        v.y = self->py;
        v.z = self->pz;
        v.w = 1.0f;
        FUN_0001d998(&a, &v);
        a.r3.w = 1.0f;
        a.r3.x = 0.0f;
        a.r3.y = 0.0f;
        a.r3.z = 0.0f;
        FUN_0004d320(&b, &DAT_002bc410, 0.017453292f * (float)self->angle);
        FUN_00022570(&b, &a, &b);
        m = self->mat;
        m.r0.x *= self->scale;
        m.r1.y *= self->scale;
        float s = (float)((double)self->scale + 0.2 * (double)self->ticks);
        m.r2.z *= s;
        FUN_00022570(&b, &b, &m);
        FUN_000e82c0(self, &b);
    }
}
