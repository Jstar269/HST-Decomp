/* HSTMATCH module=hstp_trans_main.prx start=0x0006b958 end=0x0006c10c symbol=FUN_0006b958 lang=c++ rodata=0x002cc5bc */
/* Hand-written reconstruction: port of particle_quad_0006a3f4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Add one particle (see particle_emitter_draw_0006b1a4.cpp) to a vertex buffer as two triangles, from vertex `first`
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

extern "C" void FUN_0006a70c(const char *format, ...);
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0006a70c("assertion \"%s\" failed: file \"%s\", line %d\n", text, "primitive.h", line); for (;;) {} } } while (0)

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
extern EaseFunc *const DAT_00377190[];
extern ColorFunc *const DAT_003771a0[];
extern const int DAT_003772b4[2][3];                            /* corners of the two triangles */
extern const Vec4 DAT_003daed0[4];                              /* corner positions */
extern const Vec4 DAT_003daf10[4];                              /* corner texture coordinates */
extern const Vec4 DAT_002cc270;                                 /* Y axis */
extern const Vec4 DAT_002cc280;                                 /* Z axis */
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);         /* subtract */
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);                /* scale */
float FUN_00022500(const Vec4 *, const Vec4 *);                 /* dot product */
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);         /* cross product */
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);                       /* normalize */
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);         /* matrix times vector */
void FUN_0004d6a0(Mat4 *, const Mat4 *, float);                 /* rotate about Z */
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

static inline Vec4 operator-(const Vec4 &v)
{
    return Vec4(-v.x, -v.y, -v.z, -v.w);
}

static inline float Dot(const Vec4 &a, const Vec4 &b)
{
    return FUN_00022500(&a, &b);
}

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

/* Complete a matrix that has its Z axis and an approximate Y axis. */
static inline void MakeBasis(Mat4 &m)
{
    FUN_00022540(&m.r2, &m.r2);
    m.r2.w = 0.0f;
    FUN_00022520(&m.r0, &m.r1, &m.r2);
    FUN_00022540(&m.r0, &m.r0);
    m.r0.w = 0.0f;
    FUN_00022520(&m.r1, &m.r2, &m.r0);
    m.r3 = m.r3;
}

extern "C" int FUN_0006b958(ParticleParam *self, PrimBuffer *prim, int first, View *view, const Mat4 *model)
{
    float t = 1.0f - self->lifeLeft / self->lifeTime;
    Vec4 color(255.0f, 255.0f, 255.0f, 128.0f);
    DAT_003771a0[self->colorType](&color, DAT_00377190[self->colorEase], t);
    for (int i = 0; i < 6; i++)
        prim->SetColor(first + i, color);

    Mat4 m = self->matrix;
    if (self->blend / 3 == 1) {
        m.r2 = -DAT_002cc270;
        m.r1 = model->r2;
        MakeBasis(m);
    } else {
        m.r2 = Normalize(view->position - m.r3);
        if (fabsf(Dot(m.r2, m.r1)) >= 0.99f) {
            if (fabsf(Dot(m.r2, DAT_002cc270)) >= 0.99f)
                m.r1 = DAT_002cc280;
            else
                m.r1 = DAT_002cc270;
        }
        MakeBasis(m);
    }
    float angle = DAT_00377190[self->angleEase](self->angle.from, self->angle.to, t);
    FUN_0004d6a0(&m, &m, angle);
    float width = DAT_00377190[self->widthEase](self->width.from, self->width.to, t);
    float height = DAT_00377190[self->heightEase](self->height.from, self->height.to, t);
    FUN_000224c0(&m.r0, &m.r0, width);
    FUN_000224c0(&m.r1, &m.r1, height);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            int corner = DAT_003772b4[i][j];
            Vec4 position;
            FUN_00022570(&position, &m, &DAT_003daed0[corner]);
            prim->SetPosition(first + i * 3 + j, position);
            prim->SetTexture(first + i * 3 + j, DAT_003daf10[corner]);
        }
    }
    return first + 6;
}
