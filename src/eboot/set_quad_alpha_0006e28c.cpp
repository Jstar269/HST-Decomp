/* HSTMATCH module=EBOOT.BIN start=0x0006e28c end=0x0006e7dc symbol=FUN_0006e28c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Give the four corners of a quad a grey colour with this alpha, in the next vertex buffer of its batch
   (FUN_0006e110.c sets the four positions the same way). */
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

/* Release build: assertions compile to nothing (the Sharing build keeps them, see the twin). */
#define HST_ASSERT(cond, text, line) ((void)0)

/* primitive.h (per the Sharing twin's assert strings) */
struct QuadBatch {
    char pad0[0x54];
    int current;                /* 0x54 buffer being filled */
    int maxVertex;              /* 0x58 */
    char pad5c[8];
    Vertex *buffers[2];         /* 0x64 */

    /* Colours count to 128, alpha to 255 (FUN_0006dc58 is this function out of line). */
    void SetColor(int i, const Vec4 &color)
    {
        HST_ASSERT(i < maxVertex, "i < maxVertex", 154);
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
void FUN_0005a650(QuadBatch *);         /* go to the next buffer */
void FUN_0005a670(QuadBatch *, int);    /* set the number of vertices */
}

extern "C" void FUN_0006e28c(Quad *self, float alpha)
{
    if (self->batch == 0)
        return;
    FUN_0005a650(self->batch);
    self->batch->SetColor(0, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(1, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(2, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    self->batch->SetColor(3, Vec4(128.0f, 128.0f, 128.0f, alpha * 128.0f));
    FUN_0005a670(self->batch, 4);
}
