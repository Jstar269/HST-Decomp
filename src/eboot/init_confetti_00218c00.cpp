/* HSTMATCH module=EBOOT.BIN start=0x00218c00 end=0x002190e4 symbol=FUN_00218c00 lang=c++ */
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
extern char DAT_002efb30[], DAT_0034a154;
extern Vec4 DAT_002c9850[7];
void *FUN_00000bcc(unsigned);
void *FUN_0004e780(int *, int *, int, int, int, int);
void *FUN_00051050(void *, char *, void *, int);
unsigned short *FUN_00051450(void *);
void *FUN_00000a90(unsigned);
Particle *FUN_00219150(Particle *);
Particle *FUN_002190e4(Particle *, int);
Particle *FUN_000008d8(void *, Particle *(*)(Particle *), Particle *(*)(Particle *, int), unsigned, unsigned);
void FUN_0005a500(QuadBatch *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_0005a650(QuadBatch *);
Vec4 *FUN_0006de18(Vec4 *, float, float, float, float);
void FUN_00192ce0(QuadBatch *, int, Vec4 *);
void FUN_0006dc58(QuadBatch *, int, Vec4 *);
void FUN_0005a670(QuadBatch *, int);
int FUN_0001342c();
Vec4 *FUN_00054330(Vec4 *, const Vec4 *);
}
extern "C" Confetti *FUN_00218c00(Confetti *p)
{
    p->texture = 0;
    p->items = 0;
    p->count = 0;
    int w, h;
    void *tex = FUN_00000bcc(72);
    if (tex) tex = FUN_00051050(tex, DAT_002efb30, FUN_0004e780(&w, &h, 1, 0, 8, 8), 0);
    p->texture = tex;
    unsigned short *pixels = FUN_00051450(tex);
    for (int i = 0; i < 64; ++i) pixels[i] = 0xffff;
    p->items = FUN_000008d8(FUN_00000a90(ParticleCount * sizeof(Particle) + 16), FUN_00219150, FUN_002190e4, sizeof(Particle), ParticleCount);
    for (int i = 0; i < ParticleCount; ++i) {
        Particle *item = &p->items[i];
        QuadBatch *q = &item->batch;
        FUN_0005a500(q, 1, 4, 0, 1, 0);
        FUN_0005a650(q);
        Vec4 a __attribute__((aligned(16)));
        Vec4 b __attribute__((aligned(16)));
        Vec4 c __attribute__((aligned(16)));
        Vec4 d __attribute__((aligned(16)));
        const float k = 0.0249999985f;
        FUN_00192ce0(q, 0, FUN_0006de18(&a, -k, -k, 0, 1));
        FUN_00192ce0(q, 1, FUN_0006de18(&b, -k, k, 0, 1));
        FUN_00192ce0(q, 2, FUN_0006de18(&c, k, -k, 0, 1));
        FUN_00192ce0(q, 3, FUN_0006de18(&d, k, k, 0, 1));
        if (!DAT_0034a154) {
            FUN_0006de18(&DAT_002c9850[0], 200, 0, 0, 128);
            FUN_0006de18(&DAT_002c9850[1], 0, 20, 200, 128);
            FUN_0006de18(&DAT_002c9850[2], 245, 248, 0, 128);
            FUN_0006de18(&DAT_002c9850[3], 0, 214, 15, 128);
            FUN_0006de18(&DAT_002c9850[4], 228, 0, 156, 128);
            FUN_0006de18(&DAT_002c9850[5], 0, 234, 237, 128);
            FUN_0006de18(&DAT_002c9850[6], 245, 173, 0, 128);
            DAT_0034a154 = 1;
        }
        Vec4 *color = &DAT_002c9850[unsigned(i) % 7];
        FUN_0006dc58(q, 0, color);
        FUN_0006dc58(q, 1, color);
        FUN_0006dc58(q, 2, color);
        FUN_0006dc58(q, 3, color);
        FUN_0005a670(q, 4);
        float x = 2.5f * (1.0f - 2.0f * FUN_0001342c() / 2147483648.0f);
        float z = 2.5f * (1.0f - 2.0f * FUN_0001342c() / 2147483648.0f);
        float y = -3.5f * (FUN_0001342c() / 2147483648.0f);
        Vec4 velocity __attribute__((aligned(16)));
        Vec4 pos __attribute__((aligned(16)));
        FUN_00054330(&item->velocity, FUN_0006de18(&velocity, x, y, z, 0));
        item->spin = i & 1 ? 0.87266463f : -0.87266463f;
        FUN_00054330(&item->pos, FUN_0006de18(&pos, 0, 0, 0, 0));
    }
    return p;
}
