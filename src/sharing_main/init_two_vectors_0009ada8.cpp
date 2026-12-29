/* HSTMATCH module=hstp_trans_main.prx start=0x0009ada8 end=0x0009ae80 symbol=FUN_0009ada8 lang=c++ */
/* Clone of src/eboot/init_two_vectors_00098b64.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat4 { Vec4 r[4]; };

struct Self {
    char pad000[0x5bc];
    void *model;        /* 0x5bc */
    char pad5c0[0x7d0 - 0x5c0];
    Vec4 out_a;         /* 0x7d0 */
    Vec4 out_b;         /* 0x7e0 */
};

extern "C" void FUN_00093a70(float, void *, int, int, int, int, float);
extern "C" void FUN_000a1698(Vec4 *, void *);
extern "C" void *FUN_0009573c(void *);
extern "C" void FUN_0004d5e0(Mat4 *, void *);
extern "C" void FUN_00022570(Vec4 *, Mat4 *, Vec4 *);

/* Fills the two output vectors (and clears their x and z) from the model's matrix and the marker position. */
extern "C" void FUN_0009ada8(Self *o) {
    Vec4 a;
    Mat4 ma;
    Vec4 b;
    Mat4 mb;

    FUN_00093a70(11.0f, o->model, 150, 0, 151, 0, 11.0f);
    FUN_000a1698(&a, o);
    FUN_0004d5e0(&ma, FUN_0009573c(o->model));
    FUN_00022570(&o->out_a, &ma, &a);
    o->out_a.x = 0.0f;
    o->out_a.z = 0.0f;

    FUN_00093a70(11.0f, o->model, 136, 0, 137, 0, 11.0f);
    FUN_000a1698(&b, o);
    FUN_0004d5e0(&mb, FUN_0009573c(o->model));
    FUN_00022570(&o->out_b, &mb, &b);
    o->out_b.x = 0.0f;
    o->out_b.z = 0.0f;
}
