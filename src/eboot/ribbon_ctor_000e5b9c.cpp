/* HSTMATCH module=EBOOT.BIN start=0x000e5b9c end=0x000e6d4c symbol=FUN_000e5b9c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of a ribbon: resets its samples, sets up the texture and fills both vertex buffers of a quad for each
   sample. */
#pragma inline_depth(8)
#pragma exceptions off

#include "hst/quad_buffer.h"

#define QUAD_VERTICES 4
#define QUAD_SIZE 0.27f
#define TEXTURE_DEPTH 5000.0f
#define START_STRENGTH 96.0f
#define HST_ASSERT(cond) ((void)0)

struct EmptyTag {};

/* The camera with its constructor, its destructor and its copy. */
struct SampleCamera : Camera {
    SampleCamera();
    ~SampleCamera();
    SampleCamera &operator=(const SampleCamera &o);
};

struct RibbonSample {
    int frame;              /* 0x00 */
    Vec4 position;          /* 0x10 */
    float endTime;          /* 0x20 */
    SampleCamera camera;    /* 0x30 */
    RibbonSample() : frame(0), position(0.0f, 0.0f, 0.0f, 1.0f), endTime(1.0f) {}
};

struct SampleVector {
    RibbonSample *data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned n);
    RibbonSample &operator[](unsigned i) { return data[i]; }
};

struct IndexVector {
    int *data;
    unsigned size;
    unsigned capacity;
};

struct Ribbon {
    void *vtable;           /* 0x00 */
    char pad04[0x3c - 4];
    IndexVector indices;    /* 0x3c */
    SampleVector samples;   /* 0x48 */
    char pad54[0xc0 - 0x54];
    Color color;            /* 0xc0 */
    bool shown;             /* 0xd0 */
    Texture *texture;       /* 0xd4 */
    float size;             /* 0xd8 */
    Primitive *primitives;  /* 0xdc */
    float strength;         /* 0xe0 */
};

/* The virtual functions of a ribbon. */
struct RibbonView {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Reset();
};

extern "C" {
extern void *DAT_00307634[];
void FUN_0001f06c(void *);
void FUN_0005b670(Camera *);
void FUN_0005ba00(Camera *, int);
void FUN_0005ba78(Camera *, const Camera *);
void FUN_000e85c4(SampleVector *, unsigned, EmptyTag);
void FUN_000e863c(SampleVector *, unsigned, const RibbonSample &, EmptyTag);
}

inline SampleCamera::SampleCamera() { FUN_0005b670(this); }
inline SampleCamera::~SampleCamera() { FUN_0005ba00(this, -1); }
inline SampleCamera &SampleCamera::operator=(const SampleCamera &o)
{
    FUN_0005ba78(this, &o);
    return *this;
}

inline void SampleVector::Resize(unsigned n)
{
    if (n > size)
        FUN_000e863c(this, n - size, RibbonSample(), EmptyTag());
    else if (n < size)
        FUN_000e85c4(this, size - n, EmptyTag());
}

static inline void Fill(Ribbon *self, unsigned i, const Vec4 &p0, const Vec4 &p1, const Vec4 &p2, const Vec4 &p3,
                        const Color &c)
{
    PrimitiveNext(&self->primitives[i]);
    self->primitives[i].SetPosition(0, p0);
    self->primitives[i].SetPosition(1, p1);
    self->primitives[i].SetPosition(2, p2);
    self->primitives[i].SetPosition(3, p3);
    self->primitives[i].SetColor(0, c);
    self->primitives[i].SetColor(1, c);
    self->primitives[i].SetColor(2, c);
    self->primitives[i].SetColor(3, c);
    self->primitives[i].SetTexture(0, 0.0f, 0.0f, 1.0f);
    self->primitives[i].SetTexture(1, 1.0f, 0.0f, 1.0f);
    self->primitives[i].SetTexture(2, 0.0f, 1.0f, 1.0f);
    self->primitives[i].SetTexture(3, 1.0f, 1.0f, 1.0f);
    PrimitiveSetUsed(&self->primitives[i], QUAD_VERTICES);
}

extern "C" Ribbon *FUN_000e5b9c(Ribbon *self, Texture *texture, int count)
{
    FUN_0001f06c(self);
    self->vtable = DAT_00307634;
    self->indices.data = 0;
    self->indices.size = 0;
    self->indices.capacity = 0;
    self->samples.data = 0;
    self->samples.size = 0;
    self->samples.capacity = 0;
    ((RibbonView *)self)->Reset();
    HST_ASSERT(count > 0);
    self->samples.Resize(count);
    for (int i = 0; i < count; i++) {
        RibbonSample sample;
        self->samples[i] = sample;
    }
    self->shown = false;
    self->texture = texture;
    self->size = QUAD_SIZE;
    TextureSetDepth(self->texture, TEXTURE_DEPTH);
    TextureSetBlend(self->texture, 0);
    TextureSetWrap(self->texture, 1);
    self->strength = START_STRENGTH;
    self->primitives = new Primitive[self->samples.size];
    for (unsigned i = 0; i < self->samples.size; i++) {
        PrimitiveCreate(&self->primitives[i], 1, QUAD_VERTICES, 1, 1, 0);
        Color c;
        c = self->color;
        Vec4 p0(-0.5f, -0.5f, 0.0f, 1.0f);
        Vec4 p1(0.5f, -0.5f, 0.0f, 1.0f);
        Vec4 p2(-0.5f, 0.5f, 0.0f, 1.0f);
        Vec4 p3(0.5f, 0.5f, 0.0f, 1.0f);
        p0 *= self->size;
        p1 *= self->size;
        p2 *= self->size;
        p3 *= self->size;
        Fill(self, i, p0, p1, p2, p3, c);
        Fill(self, i, p0, p1, p2, p3, c);
    }
    return self;
}
