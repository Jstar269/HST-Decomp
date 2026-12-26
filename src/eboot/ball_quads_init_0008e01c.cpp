/* HSTMATCH module=EBOOT.BIN start=0x0008e01c end=0x0008e810 symbol=FUN_0008e01c lang=c++ rodata=0x002beae0 bss=0x003386d0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Makes the two quads of the ball (its glow and its shade): one colour each, texture corners and a square of two units. */
#include "hst/ball.h"
#include "hst/fade_quads.h"

#define ALPHA_SCALE 1.9921875f          /* 128 is opaque in the colour table, 255 in a vertex */

struct Color {
    float r, g, b, a;
    Color() {}
    Color(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
};

extern "C" {
void FUN_00051398(float, void *);
void FUN_0005a500(QuadBatch *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_0005a650(QuadBatch *);
void FUN_0005a670(QuadBatch *, int);
}

static inline void SetColor(QuadBatch *q, int i, const Color &c)
{
    q->buf[q->idx][i].r = (unsigned)c.r;
    q->buf[q->idx][i].g = (unsigned)c.g;
    q->buf[q->idx][i].b = (unsigned)c.b;
    q->buf[q->idx][i].a = (unsigned)(c.a * ALPHA_SCALE);
}

/* The first vector of a vertex (named x, y, z in the shared header) is the texture coordinate here, the second one the place. */
static inline void SetTexture(QuadBatch *q, int i, float u, float v)
{
    q->buf[q->idx][i].x = u;
    q->buf[q->idx][i].y = v;
    q->buf[q->idx][i].z = 1.0f;
}

static inline void SetCorner(QuadBatch *q, int i, float x, float y, float z)
{
    q->buf[q->idx][i].u = x;
    q->buf[q->idx][i].v = y;
    q->buf[q->idx][i].q = z;
}

extern "C" void FUN_0008e01c(Ball *ball)
{
    FUN_00051398(0.0f, ball->obj450);
    static const Color colors[BALL_SLOT_COUNT] = {
        Color(27.5f, 25.0f, 10.0f, 128.0f),
        Color(127.5f, 0.0f, 1.5f, 128.0f),
    };
    float half = 1.0f;
    for (unsigned i = 0; i < BALL_SLOT_COUNT; i++) {
        QuadBatch *q = (QuadBatch *)&ball->slots[i];
        FUN_0005a500(q, 0, 4, 1, 1, 0);
        FUN_0005a650(q);
        const Color &color = colors[i];
        SetColor(q, 0, color);
        SetColor(q, 1, color);
        SetColor(q, 2, color);
        SetColor(q, 3, color);
        SetTexture(q, 0, 0.0f, 0.0f);
        SetTexture(q, 1, 1.0f, 0.0f);
        SetTexture(q, 2, 0.0f, 1.0f);
        SetTexture(q, 3, 1.0f, 1.0f);
        SetCorner(q, 0, -half, -half, 0.0f);
        SetCorner(q, 1, half, -half, 0.0f);
        SetCorner(q, 2, -half, half, 0.0f);
        SetCorner(q, 3, half, half, 0.0f);
        FUN_0005a670(q, 4);
    }
}
