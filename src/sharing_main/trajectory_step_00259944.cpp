/* HSTMATCH module=hstp_trans_main.prx start=0x00259944 end=0x00259bc8 symbol=FUN_00259944 lang=c++ */
/* Clone of src/eboot/trajectory_step_0024973c.cpp (hstclone.py tag c072907): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the animated model and its track test; exact match verified; names and types await human review. */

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
    extern B_00056b98 *DAT_003f3a78;
    extern M4 DAT_002cc260;

    unsigned char FUN_000587ac(B_00056b98 *o, int a, int b, float f);
    void FUN_00059ba8(B_00056b98 *o, int a, float f);
    void FUN_00059ac0(B_00056b98 *o, int a, int b);
    void FUN_00059d68(B_00056b98 *o, int a);
    void FUN_000224c0(V4 *out, const V4 *in, float scale);
    void FUN_00022440(V4 *out, const V4 *a, const V4 *b);
    void FUN_00055b64(B_00056b98 *dst, const M4 *src);
    void FUN_00059e58(B_00056b98 *o);
    void FUN_0005fec8(B_00056b98 *o);

    void FUN_00259944(Self *self);
}

static inline V4 Scale(const V4 &a, float s)
{
    V4 r;
    FUN_000224c0(&r, &a, s);
    return r;
}
static inline V4 Add(const V4 &a, const V4 &b)
{
    V4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

void FUN_00259944(Self *self) {
    M4 mtx;

    if (!DAT_003f3a78->IsPlaying()) {
        FUN_000587ac(DAT_003f3a78, 0, 0, 0.0f);
        B_00056b98 *o = DAT_003f3a78;
        FUN_00059ba8(o, -1, 1.0f);
        o->speed = 1.0f;
        o = DAT_003f3a78;
        FUN_00059ac0(o, 1, -1);
        o->unkc0 = 1;
        o = DAT_003f3a78;
        FUN_00059d68(o, -1);
        o->step = o->speed;
    }

    self->f4a0 = Add(self->f4a0, Scale(self->f490, 0.2f));
    mtx = DAT_002cc260;
    mtx.r3 = self->f4a0;
    FUN_00055b64(DAT_003f3a78, &mtx);

    B_00056b98 *s1 = DAT_003f3a78;
    FUN_00059e58(s1);
    FUN_0005fec8(s1);

    self->f4b4++;
}
