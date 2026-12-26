/* HSTMATCH module=hstp_trans_main.prx start=0x00228118 end=0x002285fc symbol=FUN_00228118 lang=c++ */
/* Clone of src/eboot/init_confetti_00218c00.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
#include "hst/fade_quads.h"
struct Particle {
    QuadBatch batch;
    int unk6c;
    float spin;
    char pad[12];
    Vec4 pos, velocity;
};
struct Confetti { void *texture; Particle *items; int count; };
enum { ParticleCount = 200 };
extern "C" {
extern char DAT_00397efc[], DAT_003f348c;
extern Vec4 DAT_002d9e10[7];
void *FUN_00000bcc(unsigned);
void *FUN_0004eaf8(int *, int *, int, int, int, int);
void *FUN_00051964(void *, char *, void *, int);
unsigned short *FUN_00051df0(void *);
void *FUN_00000a90(unsigned);
Particle *FUN_00228668(Particle *);
Particle *FUN_002285fc(Particle *, int);
Particle *FUN_000008d8(void *, Particle *(*)(Particle *), Particle *(*)(Particle *, int), unsigned, unsigned);
void FUN_0005b224(QuadBatch *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_0005b3a0(QuadBatch *);
Vec4 *FUN_0006f4b4(Vec4 *, float, float, float, float);
void FUN_0019f4f0(QuadBatch *, int, Vec4 *);
void FUN_0006f240(QuadBatch *, int, Vec4 *);
void FUN_0005b3fc(QuadBatch *, int);
int FUN_0001342c();
Vec4 *FUN_00054e7c(Vec4 *, const Vec4 *);
}
extern "C" Confetti *FUN_00228118(Confetti *p)
{
    p->texture = 0;
    p->items = 0;
    p->count = 0;
    int w, h;
    void *tex = FUN_00000bcc(72);
    if (tex) tex = FUN_00051964(tex, DAT_00397efc, FUN_0004eaf8(&w, &h, 1, 0, 8, 8), 0);
    p->texture = tex;
    unsigned short *pixels = FUN_00051df0(tex);
    for (int i = 0; i < 64; ++i) pixels[i] = 0xffff;
    p->items = FUN_000008d8(FUN_00000a90(ParticleCount * sizeof(Particle) + 16), FUN_00228668, FUN_002285fc, sizeof(Particle), ParticleCount);
    for (int i = 0; i < ParticleCount; ++i) {
        Particle *item = &p->items[i];
        QuadBatch *q = &item->batch;
        FUN_0005b224(q, 1, 4, 0, 1, 0);
        FUN_0005b3a0(q);
        Vec4 a __attribute__((aligned(16)));
        Vec4 b __attribute__((aligned(16)));
        Vec4 c __attribute__((aligned(16)));
        Vec4 d __attribute__((aligned(16)));
        const float k = 0.0249999985f;
        FUN_0019f4f0(q, 0, FUN_0006f4b4(&a, -k, -k, 0, 1));
        FUN_0019f4f0(q, 1, FUN_0006f4b4(&b, -k, k, 0, 1));
        FUN_0019f4f0(q, 2, FUN_0006f4b4(&c, k, -k, 0, 1));
        FUN_0019f4f0(q, 3, FUN_0006f4b4(&d, k, k, 0, 1));
        if (!DAT_003f348c) {
            FUN_0006f4b4(&DAT_002d9e10[0], 200, 0, 0, 128);
            FUN_0006f4b4(&DAT_002d9e10[1], 0, 20, 200, 128);
            FUN_0006f4b4(&DAT_002d9e10[2], 245, 248, 0, 128);
            FUN_0006f4b4(&DAT_002d9e10[3], 0, 214, 15, 128);
            FUN_0006f4b4(&DAT_002d9e10[4], 228, 0, 156, 128);
            FUN_0006f4b4(&DAT_002d9e10[5], 0, 234, 237, 128);
            FUN_0006f4b4(&DAT_002d9e10[6], 245, 173, 0, 128);
            DAT_003f348c = 1;
        }
        Vec4 *color = &DAT_002d9e10[unsigned(i) % 7];
        FUN_0006f240(q, 0, color);
        FUN_0006f240(q, 1, color);
        FUN_0006f240(q, 2, color);
        FUN_0006f240(q, 3, color);
        FUN_0005b3fc(q, 4);
        float x = 2.5f * (1.0f - 2.0f * FUN_0001342c() / 2147483648.0f);
        float z = 2.5f * (1.0f - 2.0f * FUN_0001342c() / 2147483648.0f);
        float y = -3.5f * (FUN_0001342c() / 2147483648.0f);
        Vec4 velocity __attribute__((aligned(16)));
        Vec4 pos __attribute__((aligned(16)));
        FUN_00054e7c(&item->velocity, FUN_0006f4b4(&velocity, x, y, z, 0));
        item->spin = i & 1 ? 0.87266463f : -0.87266463f;
        FUN_00054e7c(&item->pos, FUN_0006f4b4(&pos, 0, 0, 0, 0));
    }
    return p;
}
