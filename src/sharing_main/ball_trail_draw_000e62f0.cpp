/* HSTMATCH module=hstp_trans_main.prx start=0x000e62f0 end=0x000e826c symbol=FUN_000e62f0 lang=c++ data=0x0037d918 bss=0x003e1e90 */
/* Reconstruction by an AI agent: port of ball_trail_draw_000e1d28.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the trail of the ball: a strip through the recorded points, newest first, turned to the camera, that ends at the
   configured length. The strip is drawn in two parts when it crosses the net, so that the far part gets its own depth. */
#pragma inline_depth(8)
#pragma exceptions off

#define HST_SHARING_MAIN
#define AssertFailed FUN_000e5ac0
#include "hst/quad_buffer.h"

#define HEAD_ALPHA 0.8f
#define TEXTURE_BODY 0.78f      /* where the repeating part of the texture starts */
#define TEXTURE_REST 0.22f
#define DEPTH_FAR 4000.0f
#define DEPTH_NEAR 2000.0f

struct TrailConfig {
    short unk00;
    short points;           /* 0x02 */
    float min_dot;          /* 0x04 */
    float min_len;          /* 0x08 */
    float unk0c;
    float length;           /* 0x10 */
    float width;            /* 0x14 */
    char pad18[0x24 - 0x18];
    float min_width;        /* 0x24 */
    float repeat;           /* 0x28 */
    float scroll;           /* 0x2c */
};

struct Trail {
    char pad00[0x3c];
    TrailConfig *config;    /* 0x3c */
    Primitive *primitive;   /* 0x40 */
    Texture *texture;       /* 0x44 */
    char pad48[4];
    int max_count;          /* 0x4c */
    char pad50[4];
    Vec4 *points;           /* 0x54 ring of points */
    char pad58[8];
    bool enabled;           /* 0x60 */
    bool holding;           /* 0x61 */
    int count;              /* 0x64 */
    int start;              /* 0x68 */
    int head;               /* 0x6c next slot to write */
    float width;            /* 0x70 */
    float fade;             /* 0x74 */
    char pad78[8];
    Color color;            /* 0x80 */
    int hold_timer;         /* 0x90 */
    char pad94[0xc];
    Vec4 position;          /* 0xa0 */
    float used;             /* 0xb0 length that is not drawn */
};

extern "C" {
extern int DAT_003ba31c;                /* frame counter */
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
}

inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { Vec4Add(&a, &a, &b); return a; }
inline Vec4 Normalize(const Vec4 &v) { Vec4 r; Vec4Normalize(&r, &v); r.w = 0.0f; return r; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
inline float Sign(float f) { return f < 0.0f ? -1 : 1; }

extern "C" void FUN_000e62f0(Trail *self)
{
    if (!self->enabled)
        return;
    if (self->count <= 1)
        return;
    int n = 0;
    bool split = false;
    static float head_length = 2.0f;                    /* length of the head in widths */
    static float base_width = self->config->width;      /* taken from the first trail drawn */
    PrimitiveNext(self->primitive);
    float used = self->used;
    Vec4 last_left, left, last_right, right, eye, view, dir, side, p1, p0, p2;
    int depth, other_depth;
    float v;
    float travelled = 0.0f;
    bool done = false;
    bool cut = false;
    eye = g_pCamera->position;
    bool same_side = Sign(eye.z) == Sign(self->points[0].z);
    Color last, c;
    float scroll = (float)DAT_003ba31c * self->config->scroll;
    v = 1.0f - (scroll - (float)(int)scroll);
    c = self->color;
    c.w = c.w * self->fade;
    int point = self->head - 1;
    if (point < 0)
        point = self->max_count - 1;
    p2 = self->points[point];
    p1 = p2;
    TextureSetWrap(self->texture, 1);
    for (int i = 0; i < self->count; i++) {
        if (--point < 0)
            point = self->max_count - 1;
        p0 = p1;
        p1 = p2;
        if (i < self->count - 1)
            p2 = self->points[point];
        view = eye - p1;
        dir = p2 - p0;
        float width = self->width * base_width;
        side = Normalize(Cross(dir, view)) * width * Max((float)(self->count - i) / (float)self->count, self->config->min_width);
        left = p1 - side;
        right = p1 + side;
        if (i != 0) {
            if (i == 1) {
                Color head = last;
                head.w = head.w * (HEAD_ALPHA * self->fade);
                self->primitive->SetTexture(n, 1.0f, 0.0f, 1.0f);
                self->primitive->SetLimitedColor(n, head);
                self->primitive->SetPosition(n, last_left);
                self->primitive->SetTexture(n + 1, 0.0f, 0.0f, 1.0f);
                self->primitive->SetLimitedColor(n + 1, head);
                self->primitive->SetPosition(n + 1, last_right);
                Vec4 step = Normalize(dir) * self->width * head_length * base_width;
                last_left += step;
                last_right += step;
                self->primitive->SetTexture(n + 2, 1.0f, TEXTURE_BODY, 1.0f);
                self->primitive->SetLimitedColor(n + 2, head);
                self->primitive->SetPosition(n + 2, last_left);
                self->primitive->SetTexture(n + 3, 0.0f, TEXTURE_BODY, 1.0f);
                self->primitive->SetLimitedColor(n + 3, head);
                self->primitive->SetPosition(n + 3, last_right);
                n += 4;
            }
            float length = Length(left - last_left);
            float before = travelled;
            travelled += length;
            float limit = self->config->length - used;
            if (!cut && travelled > limit) {
                float rest = limit - before;
                left = last_left + Normalize(left - last_left) * rest;
                right = last_right + Normalize(right - last_right) * rest;
                travelled = before + rest;
                cut = true;
            } else if (cut || travelled >= self->config->length) {
                float rest = limit - before;
                left = last_left + Normalize(left - last_left) * rest;
                right = last_right + Normalize(right - last_right) * rest;
                travelled = before + rest;
                done = true;
            }
            v -= self->config->repeat * (length / self->config->length);
            c = self->color;
            c.w = c.w * self->fade;
            if (i == self->count - 1 || done) {
                c.w = 0.0f;
                done = true;
            }
            float texture_v = TEXTURE_BODY + TEXTURE_REST * v;
            self->primitive->SetTexture(n, 1.0f, texture_v, 1.0f);
            self->primitive->SetLimitedColor(n, c);
            self->primitive->SetPosition(n, left);
            self->primitive->SetTexture(n + 1, 0.0f, texture_v, 1.0f);
            self->primitive->SetLimitedColor(n + 1, c);
            self->primitive->SetPosition(n + 1, right);
            n += 2;
            if (!split) {
                bool crosses = (eye.z > 0.0f && left.z < 0.0f) || (eye.z < 0.0f && left.z > 0.0f);
                if (crosses) {
                    split = true;
                    depth = same_side ? DEPTH_FAR : DEPTH_NEAR;
                    other_depth = same_side ? DEPTH_NEAR : DEPTH_FAR;
                }
                if (split) {
                    PrimitiveSetUsed(self->primitive, n);
                    TextureSetDepth(self->texture, depth);
                    DrawPrimitive(self->primitive, self->texture, &IDENTITY);
                    PrimitiveNext(self->primitive);
                    TextureSetDepth(self->texture, other_depth);
                    n = 0;
                    float texture_v = TEXTURE_BODY + TEXTURE_REST * v;
            self->primitive->SetTexture(n, 1.0f, texture_v, 1.0f);
                    self->primitive->SetLimitedColor(n, c);
                    self->primitive->SetPosition(n, left);
                    self->primitive->SetTexture(n + 1, 0.0f, texture_v, 1.0f);
                    self->primitive->SetLimitedColor(n + 1, c);
                    self->primitive->SetPosition(n + 1, right);
                    n += 2;
                }
            }
            if (done)
                break;
        }
        last_left = left;
        last_right = right;
        last = c;
    }
    PrimitiveSetUsed(self->primitive, n);
    if (self->texture)
        DrawPrimitive(self->primitive, self->texture, &IDENTITY);
}
