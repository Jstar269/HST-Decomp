/* HSTMATCH module=hstp_trans_main.prx start=0x0008f8c0 end=0x00090254 symbol=FUN_0008f8c0 lang=c++ rodata=0x002cea70 bss=0x003e1a10 */
/* Reconstruction by an AI agent: port of ball_quads_init_0008e01c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Makes the two quads of the ball (its glow and its shade): one colour each, texture corners and a square of two units. */
#include "hst/ball.h"
#include "hst/fade_quads.h"

#define ALPHA_SCALE 1.9921875f          /* 128 is opaque in the colour table, 255 in a vertex */

struct Color {
    float r, g, b, a;
    Color() {}
    Color(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
};

#define HST_ASSERT(cond, line, format, text, file) \
    do { if (!(cond)) { FUN_0008f568(format, text, file, line); for (;;) {} } } while (0)

extern "C" {
void FUN_0008f568(const char *, ...);
extern const char DAT_002cc5d8[], DAT_002cc5c8[], DAT_002cc5bc[];
extern const char DAT_002cc620[];       /* "assertion ..." */
extern const char DAT_002cc610[];       /* "i < maxVertex" */
extern const char DAT_002cc604[];       /* file name */
void FUN_00051d38(float, void *);
void FUN_0005b224(QuadBatch *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_0005b3a0(QuadBatch *);
void FUN_0005b3fc(QuadBatch *, int);
}

static inline void SetColor(QuadBatch *q, int i, const Color &c)
{
    HST_ASSERT(i < q->cap, 154, DAT_002cc620, DAT_002cc610, DAT_002cc604);
    q->buf[q->idx][i].r = (unsigned)c.r;
    q->buf[q->idx][i].g = (unsigned)c.g;
    q->buf[q->idx][i].b = (unsigned)c.b;
    q->buf[q->idx][i].a = (unsigned)(c.a * ALPHA_SCALE);
}

/* The first vector of a vertex (named x, y, z in the shared header) is the texture coordinate here, the second one the place. */
static inline void SetTexture(QuadBatch *q, int i, float u, float v)
{
    HST_ASSERT(i < q->cap, 146, DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc);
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

extern "C" void FUN_0008f8c0(Ball *ball)
{
    FUN_00051d38(0.0f, ball->obj450);
    static const Color colors[BALL_SLOT_COUNT] = {
        Color(27.5f, 25.0f, 10.0f, 128.0f),
        Color(127.5f, 0.0f, 1.5f, 128.0f),
    };
    float half = 1.0f;
    for (unsigned i = 0; i < BALL_SLOT_COUNT; i++) {
        QuadBatch *q = (QuadBatch *)&ball->slots[i];
        FUN_0005b224(q, 0, 4, 1, 1, 0);
        FUN_0005b3a0(q);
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
        FUN_0005b3fc(q, 4);
    }
}
