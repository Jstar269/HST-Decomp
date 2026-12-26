/* HSTMATCH module=hstp_trans_main.prx start=0x000eec24 end=0x000ef600 symbol=FUN_000eec24 lang=c++ rodata=0x002cc5bc */
/* Reconstruction by an AI agent: port of racket_trail_draw_000e9b50.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws a racket trail: a smooth ribbon through the recorded racket lines, sixteen steps to a segment, that fades in
   towards the newest line. */
#pragma inline_depth(8)
#pragma exceptions off

#define TRAIL_LINES 40
#define TRAIL_STEPS 16
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Texture;

extern "C" void FUN_000ef600(...);

struct Vertex {
    unsigned char r, g, b, a;   /* 0x00 */
    float u, v, q;              /* 0x04 */
    float x, y, z;              /* 0x10 */
};

/* Vertex buffers that are used in turn. */
struct Primitive {
    char pad00[0x50];
    int bufferCount;        /* 0x50 */
    int current;            /* 0x54 */
    int maxVertex;          /* 0x58 */
    int used;               /* 0x5c */
    char pad60[4];
    Vertex *buffers[1];     /* 0x64 */

    void SetPosition(int i, const Vec4 &p)
    {
        buffers[current][i].x = p.x;
        buffers[current][i].y = p.y;
        buffers[current][i].z = p.z;
    }
    void SetTexture(int i, float u, float v, float q)
    {
        if (!(i < maxVertex)) {
            FUN_000ef600("assertion \"%s\" failed: file \"%s\", line %d\n", "i < maxVertex", "primitive.h", 146);
            for (;;) {}
        }
        buffers[current][i].u = u;
        buffers[current][i].v = v;
        buffers[current][i].q = q;
    }
    void SetColor(int i, float r, float g, float b, float a)
    {
        if (!(i < maxVertex)) {
            FUN_000ef600("assertion \"%s\" failed: file \"%s\", line %d\n", "i < maxVertex", "primitive.h", 154);
            for (;;) {}
        }
        buffers[current][i].r = r;
        buffers[current][i].g = g;
        buffers[current][i].b = b;
        buffers[current][i].a = 1.9921875f * a;
    }
};

extern "C" {
extern const Mat4 DAT_002cc260;     /* identity */
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_00051e30(Texture *, int, int, int, int, int, int *);
void FUN_000522c0(Texture *);
void FUN_0005b3a0(Primitive *);
void FUN_0005b3fc(Primitive *, int);
void FUN_0005b540(Primitive *, Texture *, int, const Mat4 *);
Mat4 *FUN_000ec4e0(Mat4 *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000ec4d0(Mat4 *, const Mat4 *, const Mat4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }

/* A cubic curve: four control points multiplied into a basis. */
struct TrailSpline {
    Mat4 curve;             /* 0x00 */
    const Mat4 *basis;      /* 0x40 */

    void At(float t, Vec4 &r) const
    {
        float square = t * t;
        Vec4 powers(square * t, square, t, 1.0f);
        FUN_00022570(&r, &curve, &powers);
    }
    void Set(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) { SetPoints(a, b, c, d); }
    void SetPoints(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) { SetRows(a, b, c, d); }
    void SetRows(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d)
    {
        Mat4 rows;
        FUN_000ec4d0(&curve, basis, FUN_000ec4e0(&rows, &a, &b, &c, &d));
    }
};

struct TrailColor {
    float r, g, b, a;
};

struct TrailLine {
    Vec4 tip, grip;
};

struct RacketTrail {
    const void *vtable;
    char pad004[0x3c - 4];
    Texture *texture;       /* 0x03c */
    TrailLine lines[TRAIL_LINES]; /* 0x040 */
    Primitive *primitive;   /* 0x540 */
    char pad544[0x550 - 0x544];
    TrailSpline tipSpline;  /* 0x550 */
    TrailSpline gripSpline; /* 0x5a0 */
    float strength;         /* 0x5f0 */
    int age;                /* 0x5f4 */
    int count;              /* 0x5f8 */
    int unk5fc;
    TrailColor color;       /* 0x600 */
};

extern "C" void FUN_000eec24(RacketTrail *self)
{
    if (self->strength <= 0.0f)
        return;
    unsigned count = self->count;
    if ((int)count < 4 || (int)count > TRAIL_LINES)
        return;
    TrailLine *line = self->lines;
    Vec4 tip0 = line[0].tip;
    Vec4 grip0 = line[0].grip;
    Vec4 tip1 = line[1].tip;
    Vec4 grip1 = line[1].grip;
    FUN_0005b3a0(self->primitive);
    Vec4 tip2 = line[2].tip;
    Vec4 grip2 = line[2].grip;
    line += 3;
    FUN_0005b3a0(self->primitive);
    int step = 0;
    for (unsigned i = 0; i <= count - 3; i++) {
        Vec4 tip3, grip3, tip, grip;
        if (i == count - 3) {
            tip3 = tip2 + (tip2 - tip1);
            grip3 = grip2 + (grip2 - grip1);
        } else {
            tip3 = line->tip;
            grip3 = line->grip;
        }
        self->tipSpline.Set(tip0, tip1, tip2, tip3);
        self->gripSpline.Set(grip0, grip1, grip2, grip3);
        for (unsigned j = 0; j < TRAIL_STEPS; j++) {
            float t = (float)j / (TRAIL_STEPS - 1);
            self->tipSpline.At(t, tip);
            self->gripSpline.At(t, grip);
            self->primitive->SetPosition(step * 2, tip);
            self->primitive->SetPosition(step * 2 + 1, grip);
            float part = (float)(step + 5) / (float)(unsigned)((count - 1) * (TRAIL_STEPS - 1));
            TrailColor c;
            c = self->color;
            c.a = c.a * (part * self->strength);
            self->primitive->SetColor(step * 2, c.r, c.g, c.b, c.a);
            self->primitive->SetColor(step * 2 + 1, c.r, c.g, c.b, c.a);
            float v = 1.0f - part;
            self->primitive->SetTexture(step * 2, 0.001f, v, 1.0f);
            self->primitive->SetTexture(step * 2 + 1, 0.999f, v, 1.0f);
            step++;
        }
        tip0 = tip1;
        tip1 = tip2;
        tip2 = tip3;
        grip0 = grip1;
        grip1 = grip2;
        grip2 = grip3;
        line++;
    }
    FUN_0005b3fc(self->primitive, step * 2);
    FUN_00051e30(self->texture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    FUN_0005b540(self->primitive, self->texture, 0, &DAT_002cc260);
    FUN_000522c0(self->texture);
}
