/* HSTMATCH module=hstp_trans_main.prx start=0x000f1cb8 end=0x000f2140 symbol=FUN_000f1cb8 lang=c++ */
/* Reconstruction by an AI agent: port of fade_quads_update_000ec6c8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4 &operator=(const Vec4 &o) { float a = o.x; float b = o.y; float c = o.z; float d = o.w; w = d; z = c; y = b; x = a; return *this; }
} __attribute__((aligned(16)));
struct Mat {
    Vec4 r[4];
};
#include "hst/fade_quads.h"

struct Entry {
    Mat m;
    QuadBatch *batch;
    unsigned kind;
    float scale;
    int delay;   /* 0x4c frames to wait before fading starts */
    int state;   /* 0x50 0 = waiting, 1 = fading */
    float life;  /* 0x54 starts at 1.0, drops each frame while fading */
    char pad58[8];
};
template <class T> struct It {
    T *p_;
    It(T *p) : p_(p) {}
    T &operator*() const { return *p_; }
    T *operator->() const { return p_; }
    It &operator++() { ++p_; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }
template <class T> struct Vec {
    T *data_;
    unsigned size_;
    It<T> begin() const { return It<T>(data_); }
    It<T> end() { return It<T>(data_ + size_); }
};
struct Owner {
    char pad[0x3c];
    float alpha;
    void *tbl[6];
    Vec<Entry> items;
    int pad60;
    Entry *cur;
};
extern "C" {
extern Vec4 DAT_002d0a20[4];
extern Vec4 DAT_002d0a60[4];
extern const char DAT_002cc5d8[], DAT_002cc5c8[], DAT_002cc5bc[];
extern const char DAT_002cc620[], DAT_002cc610[], DAT_002cc604[];
void FUN_000f16b0(...);
int FUN_000ce044(void);
void FUN_0005b3a0(QuadBatch *);
void FUN_0005b3fc(QuadBatch *, int);
double FUN_00020f84(float);
double FUN_00021770(double, double);
float FUN_000223c8(double);
void FUN_000f2754(Owner *);
extern float DAT_0037da5c;
}

struct Less {
    bool operator()(const float &a, const float &b) const { return a < b; }
};
static inline const float &Max(const float &a, const float &b, Less cmp = Less())
{
    return cmp(a, b) ? b : a;
}

extern "C" void FUN_000f1cb8(Owner *self)
{
    for (It<Entry> e = self->items.begin(); e != self->items.end(); ++e) {
        Entry *p = &*e;
        if (p->kind == QUAD_KIND_DEAD)
            continue;
        switch (p->state) {
        case 0:
            if (p->delay > 0) {
                if (--p->delay == 0)
                    p->state = 1;
            }
            break;
        case 1:

            float a;
            float c;
            if (FUN_000ce044() == 1 && p->kind < 4) {
                c = 128.0f;
                a = FUN_000223c8(FUN_00021770(1.125, FUN_00020f84(p->life * 32.0f)));
            } else if (p->kind == 5) {
                a = p->life * 32.0f * 2.0f;
                c = 128.0f;
            } else if (p->kind == 4) {
                c = 128.0f;
                a = p->life * self->alpha;
            } else {
                c = 128.0f;
                a = FUN_000223c8(FUN_00021770(1.125, FUN_00020f84(p->life * 32.0f)));
            }
            QuadBatch *b = p->batch;
            p->life -= 0.1f;
            p->life = Max(p->life, DAT_0037da5c);
            if (p->life <= 0.0f) {
                p->kind = QUAD_KIND_DEAD;
            } else {
                FUN_0005b3a0(b);
                float aa = a * 1.9921875f;
                for (int i = 0; i < 4; i++) {
                    b->buf[b->idx][i].u = DAT_002d0a20[i].x;
                    b->buf[b->idx][i].v = DAT_002d0a20[i].y;
                    b->buf[b->idx][i].q = DAT_002d0a20[i].z;
                    if (i >= b->cap) {
                        FUN_000f16b0(DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146);
                        for (;;) {}
                    }
                    b->buf[b->idx][i].x = DAT_002d0a60[i].x;
                    b->buf[b->idx][i].y = DAT_002d0a60[i].y;
                    b->buf[b->idx][i].z = DAT_002d0a60[i].z;
                    if (i >= b->cap) {
                        FUN_000f16b0(DAT_002cc620, DAT_002cc610, DAT_002cc604, 154);
                        for (;;) {}
                    }
                    b->buf[b->idx][i].r = c;
                    b->buf[b->idx][i].g = c;
                    b->buf[b->idx][i].b = c;
                    b->buf[b->idx][i].a = aa;
                }
                FUN_0005b3fc(b, 4);
            }
            break;
        }
    }
    FUN_000f2754(self);
}
