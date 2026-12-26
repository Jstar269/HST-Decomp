/* The guide on the ground for the player who hits (data/menu/shotline/line1): reach, hit point, target and way of the ball.
   Its source file is ShotTarget.cpp. */
#ifndef HST_HIT_GUIDE_H
#define HST_HIT_GUIDE_H

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same helpers have other addresses there, and that
   build keeps the checks of the vertex index. */
#ifdef HST_SHARING_MAIN
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#define AssertFailed FUN_002c5398
#define CHECK_VERTEX(i, format, text, file, line) \
    if (!((i) < maxVertex)) { \
        AssertFailed(format, text, file, line); \
        for (;;) {} \
    }
#else
#define Vec4Add FUN_00022418
#define Vec4Sub FUN_00022434
#define Vec4Mul FUN_00022450
#define CHECK_VERTEX(i, format, text, file, line) ((void)0)
#endif

struct Vec4;

extern "C" {
Vec4 *Vec4Add(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Sub(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Mul(Vec4 *, const Vec4 *, const Vec4 *);
float sqrtf(float);
#ifdef HST_SHARING_MAIN
void AssertFailed(const char *, const char *, const char *, int);
extern const char DAT_002cc5bc[], DAT_002cc5c8[], DAT_002cc5d8[];
extern const char DAT_002cc604[], DAT_002cc610[], DAT_002cc620[];
#endif
}

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Vec4 operator+(const Vec4 &b) const { Vec4 r; Vec4Add(&r, this, &b); return r; }
    Vec4 operator-(const Vec4 &b) const { Vec4 r; Vec4Sub(&r, this, &b); return r; }
    Vec4 operator*(const Vec4 &b) const { Vec4 r; Vec4Mul(&r, this, &b); return r; }
    Vec4 &operator*=(const Vec4 &b) { Vec4Mul(this, this, &b); return *this; }
    float At(int i) const { return ((const float *)this)[i]; }
} __attribute__((aligned(16)));

struct Vertex {
    unsigned char r, g, b, a;
    float u, v, q;         /* 0x04 */
    float x, y, z;         /* 0x10 */
};

/* A strip of vertices in a ring of buffers. */
struct Primitive {
    char pad00[0x54];
    int current;           /* 0x54 */
    int maxVertex;         /* 0x58 */
    char pad5c[0x64 - 0x5c];
    Vertex *buffer[3];     /* 0x64 */
    Primitive();
    ~Primitive();
    Vertex *Vertices() { return buffer[current]; }
    void SetByte(int i, float r, float g, float b, float a)
    {
        CHECK_VERTEX(i, DAT_002cc620, DAT_002cc610, DAT_002cc604, 154);
        Vertices()[i].r = (unsigned char)r;
        Vertices()[i].g = (unsigned char)g;
        Vertices()[i].b = (unsigned char)b;
        Vertices()[i].a = (unsigned char)(1.9921875f * a);
    }
    void SetColor(int i, const Vec4 &c) { SetByte(i, 128.0f * c.x, 128.0f * c.y, 128.0f * c.z, 128.0f * c.w); }
    void SetTexel(int i, float u, float v, float q)
    {
        CHECK_VERTEX(i, DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146);
        Vertices()[i].u = u;
        Vertices()[i].v = v;
        Vertices()[i].q = q;
    }
    void SetPos(int i, float x, float y, float z)
    {
        Vertices()[i].x = x;
        Vertices()[i].y = y;
        Vertices()[i].z = z;
    }
};

/* The texture of the marks. */
struct Canvas {
    char pad00[8];
    int width;             /* 0x08 */
    int height;            /* 0x0c */
    char pad10[0x50 - 0x10];
    Canvas();
};

enum {
    MARK_TARGET, MARK_HIT, MARK_HIT_RIGHT, MARK_HIT_LEFT, MARK_REACH, MARK_ARROW, MARK_ARROW_LEFT, MARK_ARROW_RIGHT,
    MARK_KINDS,
    MARK_COUNT = 20,
    STRIP_VERTICES = 4
};

/* What the guide shows; a replay keeps one for each frame. */
struct HitAim {
    Vec4 target;           /* 0x00 */
    float shiftX;          /* 0x10 from the target to where the aim leads */
    float shiftZ;          /* 0x14 */
    float width;           /* 0x18 how far the ball can miss it to the sides */
    float left;            /* 0x1c and on its way */
    float right;           /* 0x20 */
    float alpha;           /* 0x24 */
    short spin;            /* 0x28 */
    unsigned short showReach : 1; /* 0x2a */
    unsigned short showArrow : 1;
    unsigned short back : 1;
};

/* Node of the draw list. */
struct DrawNode {
    DrawNode();
    virtual void v0();
    char pad04[0x3c - 4];
};

struct HitGuide : DrawNode {
    unsigned char on;      /* 0x3c */
    char pad03d[3];
    Canvas canvas;         /* 0x40 */
    Primitive mark[MARK_COUNT]; /* 0x90 */
    Vec4 hit;              /* 0x950 */
    unsigned char unk960;  /* 0x960 */
    HitAim aim;            /* 0x970 */
    HitGuide();
    virtual void v0();
};

#endif
