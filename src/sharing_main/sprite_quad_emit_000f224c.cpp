/* HSTMATCH module=hstp_trans_main.prx start=0x000f224c end=0x000f2684 symbol=FUN_000f224c lang=c++ */
/* Reconstruction by an AI agent: port of sprite_quad_emit_000ecbf0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002cc5d8[];
extern const char DAT_002cc5c8[];
extern const char DAT_002cc5bc[];
extern "C" void FUN_000f16b0(const char *, ...);
extern const char DAT_002cc620[];
extern const char DAT_002cc610[];
extern const char DAT_002cc604[];
struct Vec4 {
    float v[4];
} __attribute__((aligned(16)));
struct FrameTag {};
static inline void TagHelper(FrameTag = FrameTag()) {}
struct Mat {
    Vec4 r[4];
};
#include "hst/fade_quads.h"
struct CheckedBatch { char pad[0x54]; int idx; int maxVertex; char pad5c[8]; QuadVert *buf[2]; };

struct Entry {
    Mat m;
    CheckedBatch *batch;
    unsigned kind;
    float scale;
    int delay;   /* 0x4c frames to wait before fading starts */
    int state;   /* 0x50 0 = waiting, 1 = fading */
    float life;  /* 0x54 starts at 1.0, drops each frame while fading */
    char pad58[8];
};
struct Owner {
    char pad[0x3c];
    float alpha;
    void *tbl[6];
    Entry *base;
    int count;
    int pad60;
    Entry *cur;
};
extern "C" {
extern Vec4 DAT_002d0a20[4];
extern Vec4 DAT_002d0a60[4];
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00051d40(void *, int);
int FUN_000ce044(void);
void FUN_0005b3a0(CheckedBatch *);
void FUN_0005b3fc(CheckedBatch *, int);
}

extern "C" void FUN_000f224c(Owner *self, unsigned kind, float scale, const Mat *m, int arg, int opt, float alpha)
{
    TagHelper();
    Entry *e = self->cur;
    e->kind = kind;
    e->scale = scale;
    e->m.r[0] = m->r[0];
    e->m.r[1] = m->r[1];
    e->m.r[2] = m->r[2];
    e->m.r[3] = m->r[3];
    FUN_000224c0(&e->m.r[0], &e->m.r[0], scale);
    FUN_000224c0(&e->m.r[1], &e->m.r[1], scale);
    FUN_000224c0(&e->m.r[2], &e->m.r[2], scale);
    e->m.r[3].v[3] = 1.0f;
    e->delay = arg;
    e->state = 0;
    e->life = 1.0f;
    self->alpha = alpha;
    FUN_00051d40(self->tbl[e->kind], opt);
    float a;
    float c;
    if (FUN_000ce044() == 1 && kind < 4) {
        c = 128.0f;
        a = 36.0f;
    } else if (kind == 5) {
        c = 128.0f;
        a = 64.0f;
    } else if (kind == 4) {
        a = self->alpha;
        c = 128.0f;
    } else {
        c = 128.0f;
        a = 36.0f;
    }
    CheckedBatch *b = e->batch;
    FUN_0005b3a0(b);
    float aa = a * 1.9921875f;
    for (int i = 0; i < 4; i++) {
        b->buf[b->idx][i].u = DAT_002d0a20[i].v[0];
        b->buf[b->idx][i].v = DAT_002d0a20[i].v[1];
        b->buf[b->idx][i].q = DAT_002d0a20[i].v[2];
        if (!(i < b->maxVertex)) { FUN_000f16b0(DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146); for (;;) {} }
        b->buf[b->idx][i].x = DAT_002d0a60[i].v[0];
        b->buf[b->idx][i].y = DAT_002d0a60[i].v[1];
        b->buf[b->idx][i].z = DAT_002d0a60[i].v[2];
        if (!(i < b->maxVertex)) { FUN_000f16b0(DAT_002cc620, DAT_002cc610, DAT_002cc604, 154); for (;;) {} }
        b->buf[b->idx][i].r = c;
        b->buf[b->idx][i].g = c;
        b->buf[b->idx][i].b = c;
        b->buf[b->idx][i].a = aa;
    }
    FUN_0005b3fc(b, 4);
    Entry *end = self->base + self->count;
    if (++self->cur == end)
        self->cur = self->base;
}
