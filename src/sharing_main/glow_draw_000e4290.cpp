/* HSTMATCH module=hstp_trans_main.prx start=0x000e4290 end=0x000e5ac0 symbol=FUN_000e4290 lang=c++ */
/* Reconstruction by an AI agent: port of glow_draw_000e00a4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws a glow: a quad turned to the camera in the glow's colour; a strong one first gets a brighter quad that grows and
   fades with its age. */
#pragma inline_depth(8)
#pragma exceptions off

#define HST_SHARING_MAIN
#define AssertFailed FUN_000e5ac0
#include "hst/quad_buffer.h"

#define KIND_STRONG 3
#define QUAD_VERTICES 4
#define SIZE_STRONG 2.5f
#define SIZE_NORMAL 0.9f
#define FLASH_TIME 7.0f
#define FLASH_GROWTH 0.045f
#define FLASH_GLOW 20
#define FULL_ALPHA 128.0f
#define FULL_COLOR 255.0f
#define TEXTURE_DEPTH 4000.0f

struct Glow {
    char pad00[0x3c];
    Texture *texture;       /* 0x3c */
    Vec4 position;          /* 0x40 */
    float size;             /* 0x50 */
    char pad54[0x60 - 0x54];
    Color color;            /* 0x60 */
    Primitive *primitive;   /* 0x70 */
    Primitive *flash;       /* 0x74 */
    int age;                /* 0x78 */
    int kind;               /* 0x7c */
};

static inline float AtMost(float value, float limit)
{
    if (value >= limit)
        value = limit;
    return value;
}

static inline void Fill(Primitive *&primitive, const Vec4 &p0, const Vec4 &p1, const Vec4 &p2, const Vec4 &p3,
                        const Color &c)
{
    PrimitiveNext(primitive);
    primitive->SetPosition(0, p0);
    primitive->SetPosition(1, p1);
    primitive->SetPosition(2, p2);
    primitive->SetPosition(3, p3);
    primitive->SetColor(0, c);
    primitive->SetColor(1, c);
    primitive->SetColor(2, c);
    primitive->SetColor(3, c);
    primitive->SetTexture(0, 0.0f, 0.0f, 1.0f);
    primitive->SetTexture(1, 1.0f, 0.0f, 1.0f);
    primitive->SetTexture(2, 0.0f, 1.0f, 1.0f);
    primitive->SetTexture(3, 1.0f, 1.0f, 1.0f);
    PrimitiveSetUsed(primitive, QUAD_VERTICES);
}

extern "C" void FUN_000e4290(Glow *self)
{
    Vec4 p0(-0.5f, -0.5f, 0.0f, 1.0f);
    Vec4 p1(0.5f, -0.5f, 0.0f, 1.0f);
    Vec4 p2(-0.5f, 0.5f, 0.0f, 1.0f);
    Vec4 p3(0.5f, 0.5f, 0.0f, 1.0f);
    if (self->kind == KIND_STRONG)
        self->size = SIZE_STRONG;
    else
        self->size = SIZE_NORMAL;
    p0 *= self->size;
    p1 *= self->size;
    p2 *= self->size;
    p3 *= self->size;
    if (self->kind == KIND_STRONG) {
        Color c;
        c = self->color;
        float glow = (float)(self->age * FLASH_GLOW);
        c.x += glow;
        c.y += glow;
        c.z += glow;
        c.w = FULL_ALPHA - FULL_ALPHA * (float)self->age / FLASH_TIME;
        if (c.w < 0.0f)
            c.w = 0.0f;
        c.x = AtMost(c.x, FULL_COLOR);
        c.y = AtMost(c.y, FULL_COLOR);
        c.z = AtMost(c.z, FULL_COLOR);
        Vec4 q0 = p0 * (1.0f + FLASH_GROWTH * (float)self->age);
        Vec4 q1 = p1 * (1.0f + FLASH_GROWTH * (float)self->age);
        Vec4 q2 = p2 * (1.0f + FLASH_GROWTH * (float)self->age);
        Vec4 q3 = p3 * (1.0f + FLASH_GROWTH * (float)self->age);
        Fill(self->flash, q0, q1, q2, q3, c);
        Mat4 m = IDENTITY;
        m.r1 = g_pCamera->up;
        m.r2 = g_pCamera->direction;
        m.r0 = Cross(m.r1, m.r2);
        m.r3 = self->position;
        TextureSetBlend(self->texture, 1);
        TextureSetDepth(self->texture, TEXTURE_DEPTH);
        DrawPrimitive(self->flash, self->texture, &m);
    }
    Fill(self->primitive, p0, p1, p2, p3, self->color);
    Mat4 m = IDENTITY;
    m.r1 = g_pCamera->up;
    m.r2 = g_pCamera->direction;
    m.r0 = Cross(m.r1, m.r2);
    m.r3 = self->position;
    TextureSetBlend(self->texture, 0);
    TextureSetDepth(self->texture, TEXTURE_DEPTH);
    DrawPrimitive(self->primitive, self->texture, &m);
}
