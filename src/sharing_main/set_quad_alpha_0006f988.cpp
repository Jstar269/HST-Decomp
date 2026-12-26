/* HSTMATCH module=hstp_trans_main.prx start=0x0006f988 end=0x0006ff9c symbol=FUN_0006f988 lang=c++ */
/* Reconstruction by an AI agent: port of set_quad_alpha_0006e28c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Give the four corners of a quad a grey colour with this alpha, in the next vertex buffer of its batch
   (FUN_0006f80c.c sets the four positions the same way). */
typedef unsigned char u8;

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;

    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

struct Vertex {
    u8 r, g, b, a;
    float u, v, q;
    Vec3 position;
};

extern "C" {
extern const char DAT_002cc620[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002cc604[]; /* source file name */
extern const char DAT_002cc610[]; /* "i < maxVertex" */
void FUN_0006f3e0(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0006f3e0(DAT_002cc620, text, DAT_002cc604, line); for (;;) {} } } while (0)

/* primitive.h (per the Sharing twin's assert strings) */
struct QuadBatch {
    char pad0[0x54];
    int current;                /* 0x54 buffer being filled */
    int maxVertex;              /* 0x58 */
    char pad5c[8];
    Vertex *buffers[2];         /* 0x64 */

    /* Colours count to 128, alpha to 255 (FUN_0006f240 is this function out of line). */
    void SetColor(int i, const Vec4 &color)
    {
        HST_ASSERT(i < maxVertex, DAT_002cc610, 154);
        buffers[current][i].r = (u8)color.x;
        buffers[current][i].g = (u8)color.y;
        buffers[current][i].b = (u8)color.z;
        buffers[current][i].a = (u8)(color.w * (255.0f / 128.0f));
    }
};

struct Quad {
    int unk0;
    QuadBatch *batch;
};

extern "C" {
void FUN_0005b3a0(QuadBatch *);         /* go to the next buffer */
void FUN_0005b3fc(QuadBatch *, int);    /* set the number of vertices */
}

extern "C" void FUN_0006f988(Quad *self, float alpha)
{
    if (self->batch == 0)
        return;
    FUN_0005b3a0(self->batch);
    self->batch->SetColor(0, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(1, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(2, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(3, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    FUN_0005b3fc(self->batch, 4);
}
