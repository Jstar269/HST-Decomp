/* HSTMATCH module=EBOOT.BIN start=0x0006a3f4 end=0x0006ab24 symbol=FUN_0006a3f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Add one particle (see particle_emitter_draw_00069d48.cpp) to a vertex buffer as two triangles, from vertex `first`
   on. The particle turns to the viewer or stands in the plane of its model; colour, rotation and size follow the
   easing functions it names. Returns the number of vertices in the buffer. */
#pragma inline_depth(8)
typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Vertex {
    u8 r, g, b, a;
    float u, v, q;              /* 0x04 */
    float x, y, z;              /* 0x10 */
};

/* Release build: assertions compile to nothing (the Sharing build keeps them, see the twin). */
#define HST_ASSERT(cond, text, line) ((void)0)

/* primitive.h (per the Sharing twin's assert strings) */
struct PrimBuffer {
    char pad0[0x54];
    int current;                /* 0x54 buffer being filled */
    int maxVertex;              /* 0x58 */
    char pad5c[8];
    Vertex *buffers[2];         /* 0x64 */

    void SetPosition(int i, const Vec4 &p)
    {
        buffers[current][i].x = p.x;
        buffers[current][i].y = p.y;
        buffers[current][i].z = p.z;
    }
    void SetTexture(int i, const Vec4 &t)
    {
        HST_ASSERT(i < maxVertex, "i < maxVertex", 146);
        buffers[current][i].u = t.x;
        buffers[current][i].v = t.y;
        buffers[current][i].q = t.z;
    }
    void SetColor(int i, const Vec4 &color)
    {
        HST_ASSERT(i < maxVertex, "i < maxVertex", 154);
        buffers[current][i].r = (u8)color.x;
        buffers[current][i].g = (u8)color.y;
        buffers[current][i].b = (u8)color.z;
        buffers[current][i].a = (u8)(color.w * (255.0f / 128.0f));
    }
};

struct View {
    char pad0[0x1d0];
    Vec4 position;              /* 0x1d0 */
};

struct Range {
    float from, to;
};

struct ParticleParam {
    Mat4 matrix;                /* 0x00 */
    Vec4 velocity;              /* 0x40 */
    Vec4 acceleration;          /* 0x50 */
    float lifeTime;             /* 0x60 */
    float lifeLeft;             /* 0x64 */
    float scale;                /* 0x68 */
    int texNo;                  /* 0x6c */
    int colorType;              /* 0x70 */
    Range angle;                /* 0x74 */
    Range width;                /* 0x7c */
    Range height;               /* 0x84 */
    char unk8c[8];
    u8 angleEase;               /* 0x94 */
    u8 widthEase;               /* 0x95 */
    u8 heightEase;              /* 0x96 */
    u8 colorEase;               /* 0x97 */
    u8 blend;                   /* 0x98 blend mode, plus three when the particle stands in the model's plane */
};

typedef float EaseFunc(float from, float to, float t);
typedef void ColorFunc(Vec4 *color, EaseFunc *ease, float t);

extern "C" {
float fabsf(float);
extern EaseFunc *const DAT_002d1204[];
extern ColorFunc *const DAT_002d1214[];
extern const int DAT_002d12a0[2][3];                            /* corners of the two triangles */
extern const Vec4 DAT_00331b90[4];                              /* corner positions */
extern const Vec4 DAT_00331bd0[4];                              /* corner texture coordinates */
extern const Vec4 DAT_002bc420;                                 /* Y axis */
extern const Vec4 DAT_002bc430;                                 /* Z axis */
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);         /* subtract */
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);                /* scale */
float FUN_000224d8(const Vec4 *, const Vec4 *);                 /* dot product */
Vec4 *FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);         /* cross product */
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);                       /* normalize */
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);         /* matrix times vector */
void FUN_0004d328(Mat4 *, const Mat4 *, float);                 /* rotate about Z */
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022434(&r, &a, &b);
    return r;
}

static inline Vec4 operator-(const Vec4 &v)
{
    return Vec4(-v.x, -v.y, -v.z, -v.w);
}

static inline float Dot(const Vec4 &a, const Vec4 &b)
{
    return FUN_000224d8(&a, &b);
}

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

/* Complete a matrix that has its Z axis and an approximate Y axis. */
static inline void MakeBasis(Mat4 &m)
{
    FUN_00022518(&m.r2, &m.r2);
    m.r2.w = 0.0f;
    FUN_000224f8(&m.r0, &m.r1, &m.r2);
    FUN_00022518(&m.r0, &m.r0);
    m.r0.w = 0.0f;
    FUN_000224f8(&m.r1, &m.r2, &m.r0);
    m.r3 = m.r3;
}

extern "C" int FUN_0006a3f4(ParticleParam *self, PrimBuffer *prim, int first, View *view, const Mat4 *model)
{
    float t = 1.0f - self->lifeLeft / self->lifeTime;
    Vec4 color(255.0f, 255.0f, 255.0f, 128.0f);
    DAT_002d1214[self->colorType](&color, DAT_002d1204[self->colorEase], t);
    for (int i = 0; i < 6; i++)
        prim->SetColor(first + i, color);

    Mat4 m = self->matrix;
    if (self->blend / 3 == 1) {
        m.r2 = -DAT_002bc420;
        m.r1 = model->r2;
        MakeBasis(m);
    } else {
        m.r2 = Normalize(view->position - m.r3);
        if (fabsf(Dot(m.r2, m.r1)) >= 0.99f) {
            if (fabsf(Dot(m.r2, DAT_002bc420)) >= 0.99f)
                m.r1 = DAT_002bc430;
            else
                m.r1 = DAT_002bc420;
        }
        MakeBasis(m);
    }
    float angle = DAT_002d1204[self->angleEase](self->angle.from, self->angle.to, t);
    FUN_0004d328(&m, &m, angle);
    float width = DAT_002d1204[self->widthEase](self->width.from, self->width.to, t);
    float height = DAT_002d1204[self->heightEase](self->height.from, self->height.to, t);
    FUN_00022498(&m.r0, &m.r0, width);
    FUN_00022498(&m.r1, &m.r1, height);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            int corner = DAT_002d12a0[i][j];
            Vec4 position;
            FUN_00022548(&position, &m, &DAT_00331b90[corner]);
            prim->SetPosition(first + i * 3 + j, position);
            prim->SetTexture(first + i * 3 + j, DAT_00331bd0[corner]);
        }
    }
    return first + 6;
}
