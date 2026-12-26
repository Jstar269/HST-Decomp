/* HSTMATCH module=hstp_trans_main.prx start=0x00211c10 end=0x00211ee8 symbol=FUN_00211c10 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/draw_poly_overlay_002033a8.cpp); exact match verified; names and types await human review. */
/* Draw the filled outline of a map shape as a fan of triangles around its centre, when any part of it is on screen. */
union Color {
    struct { unsigned char r, g, b, a; } c;
    unsigned value;
    Color() {}
    Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { c.r = r; c.g = g; c.b = b; c.a = a; }
};

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Texture;

struct Shape {
    char pad000[0xf0];
    unsigned char red;        /* 0x0f0 */
    unsigned char green;      /* 0x0f1 */
    unsigned char blue;       /* 0x0f2 */
    char pad0f3[0x390 - 0xf3];
    int count;                /* 0x390 */
    float ys[41];             /* 0x394 */
    float xs[41];             /* 0x438 */
    char pad4dc[0x524 - 0x4dc];
    Texture *texture;         /* 0x524 */
};

extern "C" {
extern const float DAT_0039725c;      /* 1 */
extern float DAT_003d44d0;
extern float DAT_003d44e4;
void FUN_00051d38(Texture *, float);
void FUN_00051e30(Texture *, int, int, int, int, int, int);
void FUN_000522c0(Texture *);
void FUN_00052c14(Texture *, unsigned, unsigned, unsigned, float, float, float, float, float, float, float, float, float);
}

static inline void Tri(Texture *t, const Color & a, const Color & b, const Color & c, float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2)
{
    FUN_00052c14(t, a.value, b.value, c.value, x0, y0, z0, x1, y1, z1, x2, y2, z2);
}

extern "C" void FUN_00211c10(Shape *self, float scale, int, int, const Vec4 &at)
{
    Vec4 pos = at;
    float alpha = DAT_0039725c;
    if (alpha == 0.0f)
        return;
    float s = scale / 8.0f;
    float dx = s * (DAT_003d44d0 / 410.29004f);
    float dy = s * (DAT_003d44e4 / 410.29004f);
    float cx, cy;
    float y = pos.y;
    if (1808.0f < pos.x + dx && pos.x - dx < 2288.0f && 1912.0f < y + dy && y - dy < 2184.0f) {
        Color color(self->red, self->green, self->blue, (unsigned)(192.0f * alpha));
        cx = pos.x;
        cy = y;
        cx += -1808.0f;
        cy += -1912.0f;
        Color clear(0, 0, 0, 0);
        FUN_00051d38(self->texture, 0.0f);
        FUN_00051e30(self->texture, 0, 0, 480, 272, 0, 0);
        for (int i = 0; i < self->count; i++) {
            float x0 = pos.x + (int)(self->xs[i] * dx);
            float y0 = y + (int)(self->ys[i] * dy);
            float x1 = pos.x + (int)(self->xs[i + 1] * dx);
            float y1 = y + (int)(self->ys[i + 1] * dy);
            x0 += -1808.0f;
            y0 += -1912.0f;
            x1 += -1808.0f;
            y1 += -1912.0f;
            Tri(self->texture, clear, clear, color, x0, y0, 65280.0f, x1, y1, 65280.0f, cx, cy, 65280.0f);
        }
        FUN_000522c0(self->texture);
    }
}
