/* HSTMATCH module=EBOOT.BIN start=0x00055798 end=0x000558dc symbol=FUN_00055798 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
struct Mat4 { Vec4 r0, r1, r2, r3; } __attribute__((aligned(16)));
struct Params { int mode; float a, b, c, d, e; };
struct Resource { int unk0[2]; void *data; };
struct Model {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void *m6();
    char pad04[12];
    float status;
    char pad14[0x80 - 0x14];
    float rate;
    int unk84;
    float scale;
    Resource *resource;
};
extern "C" {
extern void *DAT_003313c4, *DAT_0032b17c;
extern char DAT_00311170[];
extern const Params DAT_002d0ef0;
void FUN_00050824(void *, void *);
void FUN_00050a10(void *, float *);
void FUN_000555b4(Mat4 *, const Model *);
void FUN_0003bc08(void *, void *, void *, const Mat4 *, const Params *);
}

extern "C" void FUN_00055798(Model *self, void *data)
{
    if (!data)
        data = DAT_003313c4;
    FUN_00050824(DAT_00311170, data);
    if (self->status >= 0.0f)
        FUN_00050a10(DAT_00311170, &self->status);
    float step = self->rate * (1.0f / 30.0f);
    Params params = DAT_002d0ef0;
    params.a = params.b = params.c = params.d = params.e = step;
    Mat4 matrix;
    FUN_000555b4(&matrix, self);
    void *arg = self->m6();
    FUN_0003bc08(DAT_0032b17c, self->resource->data, arg, &matrix, &params);
    if (self->status >= 0.0f)
        FUN_00050824(DAT_00311170, data);
}
