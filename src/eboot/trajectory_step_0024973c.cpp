/* HSTMATCH module=EBOOT.BIN start=0x0024973c end=0x002499c0 symbol=FUN_0024973c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the animated model and its track test; exact match verified; names and types await human review. */

struct V4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct M4 {
    V4 r0, r1, r2, r3;
};

#include "hst/bounce_mark.h"

struct Self {
    char pad0[0x490];
    V4 f490;         // 0x490 (1168)
    V4 f4a0;         // 0x4a0 (1184)
    char pad1[0x4b4 - 0x4b0];
    int f4b4;        // 0x4b4 (1204)
};

extern "C" {
    extern B_00056b98 *DAT_0034a748;
    extern M4 DAT_002bc410;

    unsigned char FUN_00057b58(B_00056b98 *o, int a, int b, float f);
    void FUN_00058ec4(B_00056b98 *o, int a, float f);
    void FUN_00058ddc(B_00056b98 *o, int a, int b);
    void FUN_00059084(B_00056b98 *o, int a);
    void FUN_00022498(V4 *out, const V4 *in, float scale);
    void FUN_00022418(V4 *out, const V4 *a, const V4 *b);
    void FUN_00055044(B_00056b98 *dst, const M4 *src);
    void FUN_00059174(B_00056b98 *o);
    void FUN_0005f0d8(B_00056b98 *o);

    void FUN_0024973c(Self *self);
}

static inline V4 Scale(const V4 &a, float s)
{
    V4 r;
    FUN_00022498(&r, &a, s);
    return r;
}
static inline V4 Add(const V4 &a, const V4 &b)
{
    V4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

void FUN_0024973c(Self *self) {
    M4 mtx;

    if (!DAT_0034a748->IsPlaying()) {
        FUN_00057b58(DAT_0034a748, 0, 0, 0.0f);
        B_00056b98 *o = DAT_0034a748;
        FUN_00058ec4(o, -1, 1.0f);
        o->speed = 1.0f;
        o = DAT_0034a748;
        FUN_00058ddc(o, 1, -1);
        o->unkc0 = 1;
        o = DAT_0034a748;
        FUN_00059084(o, -1);
        o->step = o->speed;
    }

    self->f4a0 = Add(self->f4a0, Scale(self->f490, 0.2f));
    mtx = DAT_002bc410;
    mtx.r3 = self->f4a0;
    FUN_00055044(DAT_0034a748, &mtx);

    B_00056b98 *s1 = DAT_0034a748;
    FUN_00059174(s1);
    FUN_0005f0d8(s1);

    self->f4b4++;
}
