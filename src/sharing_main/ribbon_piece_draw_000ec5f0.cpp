/* HSTMATCH module=hstp_trans_main.prx start=0x000ec5f0 end=0x000ecdb0 symbol=FUN_000ec5f0 lang=c++ rodata=0x002cc604 */
/* Reconstruction by an AI agent: port of ribbon_piece_draw_000e75f4.cpp from the other module with its assertions; exact match verified; names and types await human review. */
/* Draws one piece of the ribbon: a quad in the ribbon's colour, faded with the age of the sample, at the sample's position and turned to the camera. */
#pragma inline_depth(8)
#pragma exceptions off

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

extern "C" void FUN_000e5ac0(...);

struct Texture;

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
    Vertex *buffers[3];     /* 0x64 */

    void SetColor(int i, float r, float g, float b, float a)
    {
        if (!(i < maxVertex)) {
            FUN_000e5ac0("assertion \"%s\" failed: file \"%s\", line %d\n", "i < maxVertex", "primitive.h", 154);
            for (;;) {}
        }
        buffers[current][i].r = r;
        buffers[current][i].g = g;
        buffers[current][i].b = b;
        buffers[current][i].a = 1.9921875f * a;
    }
};

struct Camera {
    char pad000[0x1e0];
    Vec4 direction;         /* 0x1e0 */
    Vec4 up;                /* 0x1f0 */
    char pad200[0x2c0 - 0x200];
};

struct TrailColor {
    float r, g, b, a;
};

struct RibbonSample {
    char pad00[0x10];
    Vec4 position;          /* 0x10 */
    float endTime;          /* 0x20 */
    char pad24[0xc];
    Camera camera;          /* 0x30 */
};

struct Ribbon {
    char pad00[0xc0];
    TrailColor color;       /* 0xc0 */
    char padd0[4];
    Texture *texture;       /* 0xd4 */
    char padd8[4];
    Primitive *primitives;  /* 0xdc */
    float strength;         /* 0xe0 */
    char pade4[8];
    float alpha;            /* 0xec */
};

extern Camera *DAT_003da704;

extern "C" {
extern const Mat4 DAT_002cc260;     /* identity */
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00051e30(Texture *, int, int, int, int, int, int *);
void FUN_000522c0(Texture *);
void FUN_0005b3a0(Primitive *);
void FUN_0005b3fc(Primitive *, int);
void FUN_0005b540(Primitive *, Texture *, const Camera *, const Mat4 *);
void FUN_0005c700(Camera *, const Camera *);
}

inline Vec4 Cross(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022520(&r, &a, &b); return r; }

extern "C" void FUN_000ec5f0(Ribbon *self, RibbonSample *sample, void *unused, int index)
{
    FUN_0005c700(&sample->camera, DAT_003da704);
    TrailColor c;
    c = self->color;
    c.a = self->alpha * (sample->endTime * self->strength);
    FUN_0005b3a0(&self->primitives[index]);
    self->primitives[index].SetColor(0, c.r, c.g, c.b, c.a);
    self->primitives[index].SetColor(1, c.r, c.g, c.b, c.a);
    self->primitives[index].SetColor(2, c.r, c.g, c.b, c.a);
    self->primitives[index].SetColor(3, c.r, c.g, c.b, c.a);
    FUN_0005b3fc(&self->primitives[index], 4);
    Mat4 m = DAT_002cc260;
    m.r1 = DAT_003da704->up;
    m.r2 = DAT_003da704->direction;
    m.r0 = Cross(m.r1, m.r2);
    m.r3 = sample->position;
    FUN_00051e30(self->texture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    FUN_0005b540(&self->primitives[index], self->texture, &sample->camera, &m);
    FUN_000522c0(self->texture);
}
