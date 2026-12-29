/* HSTMATCH module=hstp_trans_main.prx start=0x000e8c68 end=0x000ea18c symbol=FUN_000e8c68 lang=c++ */
/* Reconstruction by an AI agent: port of speed_line_draw_000e42d8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `next` is used again for the step of the colour; about 90 forms with a variable of its own, a step counted up, or the size worked out in an inline function leave 5 words or more. */
/* Draws the speed lines: a quad for every live particle that is far enough from the emission point, turned with the
   camera, that grows and fades with its age. */
#pragma inline_depth(8)

#define HST_SHARING_MAIN
#define AssertFailed FUN_000e5ac0
#include "hst/quad_buffer.h"

#define DEGREE 0.017453292f
#define SIZE_SCALE 0.7f
#define FULL_ALPHA 128.0f

template <class T, int N> struct Array {
    T v[N];
    T &operator[](unsigned i) { return v[i]; }
};

struct Particle {
    bool alive;                         /* 0x00 */
    int life_step, life_time;           /* 0x04 */
    int approach;                       /* 0x0c */
    int life[2];                        /* 0x10 */
    Array<float, 3> size;               /* 0x18 */
    char pad24[0x30 - 0x24];
    Vec4 pos;                           /* 0x30 */
    float pitch, yaw, roll;             /* 0x40 */
    char pad4c[4];
    Array<int, 2> fade;                  /* 0x50 */
    int fade_step, fade_time;           /* 0x58 */
    Array<int, 2> grow;                  /* 0x60 */
    int grow_step, grow_time;           /* 0x68 */
};

struct Config {
    const unsigned &Color(unsigned i) const { return color[i]; }

    short unk00;
    short capacity;                     /* 0x02 */
    char pad04[4];
    float interval;                     /* 0x08 */
    float distance;                     /* 0x0c */
    int life;                           /* 0x10 */
    float life_ratio, fade_ratio, grow_ratio;   /* 0x14 */
    short approach;                     /* 0x20 */
    float size[3];                      /* 0x24 */
    float size_random;                  /* 0x30 */
    signed char oriented;               /* 0x34 */
    unsigned color[3];           /* 0x38 */
};

struct Emitter {
    char pad00[0x3c];
    Config *config;                     /* 0x3c */
    Primitive *primitive;               /* 0x40 */
    char pad44[4];
    Texture *texture;                   /* 0x48 */
    char pad4c[4];
    Particle *particle;                 /* 0x50 */
    char pad54[4];
    bool enabled, emitting, started;    /* 0x58 */
    int next;                           /* 0x5c */
    float timer;                        /* 0x60 */
    char pad64[0xc];
    Vec4 pos;                           /* 0x70 */
    Vec4 origin;                        /* 0x80 */
    Vec4 dir;                           /* 0x90 */
    int live;                           /* 0xa0 */
    float alpha;                        /* 0xa4 */
    float unka8;                        /* 0xa8 */
    int angle;                          /* 0xac */
    Color color;                       /* 0xb0 */
};

extern "C" {
float FUN_0001d4f4(const Vec4 *);
float FUN_0001d54c(const Vec4 *);
void FUN_0001d430(Vec4 *, unsigned);
void FUN_0004d5f8(float, Mat4 *, const Mat4 *);
void FUN_0004d64c(float, Mat4 *, const Mat4 *);
void FUN_0004d6a0(float, Mat4 *, const Mat4 *);
}

static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
static inline float Square(float f) { return f * f; }

extern "C" void FUN_000e8c68(Emitter *self)
{
    if (!self->enabled)
        return;
    if (self->live == 0)
        return;
    if (!self->texture)
        return;
    Mat4 m;
    int n = 0;
    PrimitiveNext(self->primitive);
    float pitch, yaw;
    if (!self->config->oriented) {
        pitch = FUN_0001d4f4(&g_pCamera->direction);
        yaw = FUN_0001d54c(&g_pCamera->direction);
    } else {
        yaw = pitch = 0.0f;
    }
    Vec4 origin = self->origin;
    float near = Square(self->config->distance);
    for (int i = 0; i < self->config->capacity; i++) {
        Mat4 view = IDENTITY;
        if (i % 2 == 0)
            FUN_0004d6a0(DEGREE * (float)self->angle, &view, &IDENTITY);
        else
            FUN_0004d6a0(-DEGREE * (float)self->angle, &view, &IDENTITY);
        FUN_0004d64c(yaw, &view, &view);
        FUN_0004d5f8(pitch, &view, &view);
        Particle *p = &self->particle[i];
        if (!p->alive)
            continue;
        Vec4 d = p->pos - origin;
        if (d.x * d.x + d.z * d.z <= near)
            continue;
        int step = p->fade_step;
        int next = step + 1;
        float fade = (float)p->fade_time;
        fade /= (float)p->fade[step];
        float size = Lerp(p->size[step], p->size[next], fade);
        size *= SIZE_SCALE;
        size *= self->alpha;
        next = p->grow_step;
        float t = (float)p->grow_time / (float)p->grow[next];
        Vec4 from, to;
        FUN_0001d430(&from, self->config->Color(next));
        FUN_0001d430(&to, self->config->Color(next + 1));
        Color color = self->color;
        color.w = FULL_ALPHA * Square(1.0f - t);
        if (color.w >= FULL_ALPHA)
            color.w = FULL_ALPHA;
        Vec4Scale(&color, &color, self->alpha);
        FUN_0004d64c(p->yaw, &m, &view);
        FUN_0004d5f8(p->pitch, &m, &m);
        FUN_0004d6a0(p->roll, &m, &m);
        Vec4 right = m.r0 * size;
        Vec4 up = m.r1 * size;
        Vec4 p0 = p->pos - right - up;
        Vec4 p1 = p->pos + right - up;
        Vec4 p2 = p->pos - right + up;
        Vec4 p3 = p->pos + right + up;
        self->primitive->SetTexture(n, 0.0f, 0.0f, 1.0f);
        self->primitive->SetLimitedColor(n, color);
        self->primitive->SetPosition(n, p0);
        self->primitive->SetTexture(n + 1, 1.0f, 0.0f, 1.0f);
        self->primitive->SetLimitedColor(n + 1, color);
        self->primitive->SetPosition(n + 1, p1);
        self->primitive->SetTexture(n + 2, 0.0f, 1.0f, 1.0f);
        self->primitive->SetLimitedColor(n + 2, color);
        self->primitive->SetPosition(n + 2, p2);
        self->primitive->SetTexture(n + 3, 0.0f, 1.0f, 1.0f);
        self->primitive->SetLimitedColor(n + 3, color);
        self->primitive->SetPosition(n + 3, p2);
        self->primitive->SetTexture(n + 4, 1.0f, 1.0f, 1.0f);
        self->primitive->SetLimitedColor(n + 4, color);
        self->primitive->SetPosition(n + 4, p3);
        self->primitive->SetTexture(n + 5, 1.0f, 0.0f, 1.0f);
        self->primitive->SetLimitedColor(n + 5, color);
        self->primitive->SetPosition(n + 5, p1);
        n += 6;
    }
    PrimitiveSetUsed(self->primitive, n);
    DrawPrimitive(self->primitive, self->texture, &IDENTITY);
}
