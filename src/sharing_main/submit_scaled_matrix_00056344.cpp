/* HSTMATCH module=hstp_trans_main.prx start=0x00056344 end=0x00056488 symbol=FUN_00056344 lang=c++ */
/* Clone of src/eboot/submit_scaled_matrix_00055798.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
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
extern void *DAT_003da704, *DAT_003d44bc;
extern char DAT_003ba4b0[];
extern const Params DAT_00376b28;
void FUN_00051138(void *, void *);
void FUN_00051324(void *, float *);
void FUN_00056160(Mat4 *, const Model *);
void FUN_0003bc30(void *, void *, void *, const Mat4 *, const Params *);
}

extern "C" void FUN_00056344(Model *self, void *data)
{
    if (!data)
        data = DAT_003da704;
    FUN_00051138(DAT_003ba4b0, data);
    if (self->status >= 0.0f)
        FUN_00051324(DAT_003ba4b0, &self->status);
    float step = self->rate * (1.0f / 30.0f);
    Params params = DAT_00376b28;
    params.a = params.b = params.c = params.d = params.e = step;
    Mat4 matrix;
    FUN_00056160(&matrix, self);
    void *arg = self->m6();
    FUN_0003bc30(DAT_003d44bc, self->resource->data, arg, &matrix, &params);
    if (self->status >= 0.0f)
        FUN_00051138(DAT_003ba4b0, data);
}
