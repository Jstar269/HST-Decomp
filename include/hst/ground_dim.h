/* The dimming of the ground (0x0013b394, twin 0x001469e0). Some sources define its step in front of
   their own function (helpers=): after a function with soft-double arithmetic MWCC keeps a0 to a3 free in the code
   before every later conversion call, as retail does there. C++ only. */
#ifndef HST_GROUND_DIM_H
#define HST_GROUND_DIM_H

struct Color {
    float r, g, b;
};

struct DimGround {
    char pad0000[0xe30];
    Color ambient;          /* 0x0e30 */
    char pad0e3c[0xe50 - 0xe3c];
    Color diffuse;          /* 0x0e50 */
    char pad0e5c[0x1460 - 0xe5c];
    Color baseAmbient;      /* 0x1460 */
    char pad146c[0x1480 - 0x146c];
    Color baseDiffuse;      /* 0x1480 */
    char pad148c[0x14b2 - 0x148c];
    bool dimming;           /* 0x14b2 */
    char pad14b3;
    int dimFrame;           /* 0x14b4 */
};

/* The frame counter runs down to 0: the ambient and the diffuse colour go from their normal values to the dim ones.
   A negative counter runs on to -10, where both colours have come back to the normal values. */
inline void DimStep(DimGround *self)
{
    if (self->dimFrame >= 0) {
        self->ambient.r = self->baseAmbient.r - (5 - self->dimFrame) * (self->baseAmbient.r - 0.1f) / 5.0f;
        self->ambient.g = self->baseAmbient.g - (5 - self->dimFrame) * (self->baseAmbient.g - 0.1f) / 5.0f;
        self->ambient.b = self->baseAmbient.b - (5 - self->dimFrame) * (self->baseAmbient.b - 0.1f) / 5.0f;
        self->diffuse.r = self->baseDiffuse.r - (4 - self->dimFrame) * (self->baseDiffuse.r - 0.1f) / 5.0f;
        self->diffuse.g = self->baseDiffuse.g - (4 - self->dimFrame) * (self->baseDiffuse.g - 0.4f) / 5.0f;
        self->diffuse.b = self->baseDiffuse.b - (4 - self->dimFrame) * (self->baseDiffuse.b - 0.15f) / 5.0f;
        self->dimFrame--;
        if (self->dimFrame < 0)
            self->dimming = false;
    } else if (self->dimFrame < 0) {
        self->ambient.r = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseAmbient.r) / 5.0;
        self->ambient.g = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseAmbient.g) / 5.0;
        self->ambient.b = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseAmbient.b) / 5.0;
        self->diffuse.r = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseDiffuse.r) / 5.0;
        self->diffuse.g = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseDiffuse.g) / 5.0;
        self->diffuse.b = 0.1 + (self->dimFrame + 5) * (0.1 - self->baseDiffuse.b) / 5.0;
        self->dimFrame--;
        if (self->dimFrame < -10)
            self->dimming = false;
    }
}

#endif
