/* HSTMATCH module=hstp_trans_main.prx start=0x002c64b0 end=0x002c6c50 symbol=FUN_002c64b0 lang=c++ */
/* Reconstruction by an AI agent: port of hit_guide_mark_002b67d8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x0, float y0, float z0, float w0) : x(x0), y(y0), z(z0), w(w0) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Vertex {
    u8 r, g, b, a;
    char pad04[28 - 4];
};

/* A strip of vertices in a ring of buffers. */
struct Strip {
    char pad00[0x54];
    int current;           /* 0x54 */
    int maxVertex;         /* 0x58 */
    char pad5c[0x64 - 0x5c];
    Vertex *buffer[3];     /* 0x64 */
    Vertex *Vertices() { return buffer[current]; }
};

struct Canvas {
    char pad00[0x50];
};

enum { STRIP_VERTICES = 4, MARK_COUNT = 8 };

struct HitGuide {
    char pad000[0x40];
    Canvas canvas;         /* 0x40 */
    Strip mark[MARK_COUNT]; /* 0x90 */
};

extern "C" {
extern const char DAT_002cc604[], DAT_002cc610[], DAT_002cc620[]; /* the file, the condition and the text of the assertion */
void FUN_002c5398(const char *, const char *, const char *, int);
extern const Vec4 DAT_002cc260, DAT_002cc270, DAT_002cc280;
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0005b3a0(Strip *);
void FUN_0005b3fc(Strip *, int);
void FUN_0005b448(Strip *, Canvas *, const Mat4 *);
}

inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022478(&r, &a, &b);
    return r;
}

static inline void SetByte(Strip *strip, int i, float r, float g, float b, float a)
{
    if (!(i < strip->maxVertex)) {
        FUN_002c5398(DAT_002cc620, DAT_002cc610, DAT_002cc604, 154);
        for (;;) {
        }
    }
    strip->Vertices()[i].r = (u8)r;
    strip->Vertices()[i].g = (u8)g;
    strip->Vertices()[i].b = (u8)b;
    strip->Vertices()[i].a = (u8)(1.9921875f * a);
}

static inline void SetColor(Strip *strip, int i, const Vec4 &c, float a)
{
    SetByte(strip, i, 128.0f * c.x, 128.0f * c.y, 128.0f * c.z, a);
}

/* Draws one mark of the hitting guide at a place on the ground; an alpha below 0 keeps the colour of the mark. */
extern "C" void FUN_002c64b0(HitGuide *self, int mark, float width, float depth, float alpha, Vec4 pos,
                             Vec4 scale)
{
    Strip *strip = &self->mark[mark];
    if (alpha >= 0.0f) {
        float a = 128.0f * alpha;
        FUN_0005b3a0(strip);
        SetColor(strip, 0, Vec4(1.0f, 1.0f, 1.0f, 1.0f), a);
        SetColor(strip, 1, Vec4(1.0f, 1.0f, 1.0f, 1.0f), a);
        SetColor(strip, 2, Vec4(1.0f, 1.0f, 1.0f, 1.0f), a);
        SetColor(strip, 3, Vec4(1.0f, 1.0f, 1.0f, 1.0f), a);
        FUN_0005b3fc(strip, STRIP_VERTICES);
    }
    Vec4 size = Vec4(width, 1.0f, depth, 1.0f) * scale;
    Mat4 mat;
    mat.r0 = DAT_002cc260 * size;
    mat.r1 = DAT_002cc270 * size;
    mat.r2 = DAT_002cc280 * size;
    mat.r3 = pos * scale;
    FUN_0005b448(strip, &self->canvas, &mat);
}
