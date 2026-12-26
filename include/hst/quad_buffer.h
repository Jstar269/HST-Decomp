/* Quads of the ball and racket effects: vectors, the 28-byte vertex, the buffers that hold the quads and the calls that
   draw them. C++ only. */
#ifndef HST_QUAD_BUFFER_H
#define HST_QUAD_BUFFER_H

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define ALPHA_SCALE 1.9921875f  /* alpha 0..128 to 0..255 */

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same helpers have other addresses there, and that
   build keeps the checks of the vertex index. */
#ifdef HST_SHARING_MAIN
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Scale FUN_000224c0
#define Vec4Cross FUN_00022520
#define Vec4Normalize FUN_00022540
#define TextureSetDepth FUN_00051d38
#define TextureSetBlend FUN_00051d40
#define TextureSetWrap FUN_00051d9c
#define PrimitiveCreate FUN_0005b224
#define TextureBegin FUN_00051e30
#define TextureEnd FUN_000522c0
#define PrimitiveNext FUN_0005b3a0
#define PrimitiveSetUsed FUN_0005b3fc
#define PrimitiveDraw FUN_0005b540
#define IDENTITY DAT_002cc260
#define g_pCamera DAT_003da704
#define MAX_ALPHA DAT_0037d86c
#ifndef AssertFailed    /* each object file has its own copy; a source of another one defines it before the include */
#define AssertFailed FUN_000ef600
#endif
#define CHECK_VERTEX(i, format, text, file, line) \
    if (!((i) < maxVertex)) { \
        AssertFailed(format, text, file, line); \
        for (;;) {} \
    }
#else
#define Vec4Add FUN_00022418
#define Vec4Sub FUN_00022434
#define Vec4Scale FUN_00022498
#define Vec4Cross FUN_000224f8
#define Vec4Normalize FUN_00022518
#define TextureSetDepth FUN_00051398
#define TextureSetBlend FUN_000513a0
#define TextureSetWrap FUN_000513fc
#define PrimitiveCreate FUN_0005a500
#define TextureBegin FUN_00051490
#define TextureEnd FUN_0005185c
#define PrimitiveNext FUN_0005a650
#define PrimitiveSetUsed FUN_0005a670
#define PrimitiveDraw FUN_0005a770
#define IDENTITY DAT_002bc410
#define g_pCamera DAT_003313c4
#define MAX_ALPHA DAT_002d6b0c
#define CHECK_VERTEX(i, format, text, file, line) ((void)0)
#endif

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    Vec4 operator+(const Vec4 &o) const;
    Vec4 operator-(const Vec4 &o) const;
    Vec4 operator*(float s) const;
} __attribute__((aligned(16)));

typedef Vec4 Color;     /* red, green, blue and alpha in x, y, z and w */

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Texture;
struct Primitive;

struct Camera {
    char pad000[0x1d0];
    Vec4 position;          /* 0x1d0 */
    Vec4 direction;         /* 0x1e0 */
    Vec4 up;                /* 0x1f0 */
    char pad200[0x2c0 - 0x200];
};

extern Camera *g_pCamera;

extern "C" {
extern const Mat4 IDENTITY;
void Vec4Add(Vec4 *, const Vec4 *, const Vec4 *);
void Vec4Sub(Vec4 *, const Vec4 *, const Vec4 *);
void Vec4Scale(Vec4 *, const Vec4 *, float);
void Vec4Cross(Vec4 *, const Vec4 *, const Vec4 *);
void Vec4Normalize(Vec4 *, const Vec4 *);
void TextureSetDepth(Texture *, float);
void TextureSetBlend(Texture *, int);
void TextureSetWrap(Texture *, int);
void PrimitiveCreate(Primitive *, int, int, int, int, int);
void TextureBegin(Texture *, int, int, int, int, int, int *);
void TextureEnd(Texture *);
void PrimitiveNext(Primitive *);            /* takes the next buffer */
void PrimitiveSetUsed(Primitive *, int);
void PrimitiveDraw(Primitive *, Texture *, const Camera *, const Mat4 *);
extern float MAX_ALPHA;
#ifdef HST_SHARING_MAIN
void AssertFailed(const char *, ...);
extern const char DAT_002cc5bc[], DAT_002cc5c8[], DAT_002cc5d8[];
extern const char DAT_002cc604[], DAT_002cc610[], DAT_002cc620[];
extern const char DAT_002d09d4[], DAT_002d09e0[], DAT_002d09f0[];
#endif
}

inline float Min(const float &a, const float &b)
{
    float r = a > b ? b : a;
    return r;
}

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

    Primitive();
    ~Primitive();

    void SetPosition(int i, const Vec4 &p)
    {
        buffers[current][i].x = p.x;
        buffers[current][i].y = p.y;
        buffers[current][i].z = p.z;
    }
    void SetTexture(int i, float u, float v, float q)
    {
        CHECK_VERTEX(i, DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146);
        buffers[current][i].u = u;
        buffers[current][i].v = v;
        buffers[current][i].q = q;
    }
    void SetColor(int i, const Color &c)
    {
        CHECK_VERTEX(i, DAT_002cc620, DAT_002cc610, DAT_002cc604, 154);
        buffers[current][i].r = c.x;
        buffers[current][i].g = c.y;
        buffers[current][i].b = c.z;
        buffers[current][i].a = ALPHA_SCALE * c.w;
    }
    void SetLimitedColor(int i, const Color &c)
    {
        CHECK_VERTEX(i, DAT_002d09f0, DAT_002d09e0, DAT_002d09d4, 172);
        buffers[current][i].r = c.x;
        buffers[current][i].g = c.y;
        buffers[current][i].b = c.z;
        buffers[current][i].a = ALPHA_SCALE * Min(c.w, MAX_ALPHA);
    }
};

inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; Vec4Add(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; Vec4Sub(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const
{
    Vec4 scaled;
    Vec4Scale(&scaled, this, s);
    Vec4 r = scaled;
    return r;
}
inline Vec4 operator*(float s, const Vec4 &a) { return a * s; }
inline Vec4 &operator*=(Vec4 &a, float s) { return a = a * s; }
inline Vec4 Cross(const Vec4 &a, const Vec4 &b) { Vec4 r; Vec4Cross(&r, &a, &b); return r; }

static inline void DrawPrimitive(Primitive *const &primitive, Texture *const &texture, const Mat4 *world)
{
    TextureBegin(texture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    PrimitiveDraw(primitive, texture, 0, world);
    TextureEnd(texture);
}

#endif
