/* HSTMATCH module=EBOOT.BIN start=0x00055798 end=0x000558dc symbol=FUN_00055798 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model types, and the matrix comes back by value; exact match verified; names and types await human review. */
#include "hst/model.h"
#include "hst/vec4_math.h"
/* Mode and five times. */
struct Params { int mode; float a, b, c, d, e; };
extern "C" {
extern void *DAT_003313c4, *DAT_0032b17c;
extern char DAT_00311170[];
extern const Params DAT_002d0ef0;
void FUN_00050824(void *, void *);
void FUN_00050a10(void *, float *);
Mat4 FUN_000555b4(const Model *);
void FUN_0003bc08(void *, void *, void *, const Mat4 *, const Params *);
}

extern "C" void FUN_00055798(Model *self, void *data)
{
    if (!data)
        data = DAT_003313c4;
    FUN_00050824(DAT_00311170, data);
    if (self->status[0] >= 0.0f)
        FUN_00050a10(DAT_00311170, self->status);
    float step = self->rate * (1.0f / 30.0f);
    Params params = DAT_002d0ef0;
    params.a = params.b = params.c = params.d = params.e = step;
    Mat4 matrix = FUN_000555b4(self);
    void *arg = self->m6();
    FUN_0003bc08(DAT_0032b17c, self->resource->data, arg, &matrix, &params);
    if (self->status[0] >= 0.0f)
        FUN_00050824(DAT_00311170, data);
}
