/* HSTMATCH module=EBOOT.BIN start=0x000ebdfc end=0x000ec0ec symbol=FUN_000ebdfc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Constructor of the owner of the fading quads (see sprite_quad_emit_000ecbf0.cpp): 16 entries, each with its own
   vertex batch filled with one 128-grey quad. */
#pragma inline_depth(8)
#include "hst/fade_quads.h"

struct Vec4 {
    float v[4];
} __attribute__((aligned(16)));

struct EmptyTag {};

struct Entry {
    char pad00[0x40];
    QuadBatch *batch;         /* 0x40 */
    char pad44[0x60 - 0x44];
};

template <class T>
struct Vector {
    T *begin;
    int count;
    int capacity;
    T &operator[](unsigned int i) { return begin[i]; }
    Vector() : begin(0), count(0), capacity(0) {}
};

struct Base {
    void *vtable;
    char pad04[0x3c - 0x04];
    float alpha;              /* 0x3c */
};

struct Owner : Base {
    void *table[6];           /* 0x40 */
    Vector<Entry> entries;    /* 0x58 */
    Entry *current;           /* 0x64 */
    Vector<int> second;       /* 0x68 */
};

extern "C" {
extern void *DAT_00307728[];
extern Vec4 DAT_002c07b0[4];    /* texture corners */
extern Vec4 DAT_002c07f0[4];    /* positions */
void FUN_0001f06c(Base *);
void FUN_000ed628(Vector<Entry> *, int count);
void *FUN_00000bcc(unsigned int size);
QuadBatch *FUN_0005a8ec(void *);
void FUN_0005a500(QuadBatch *, int, int capacity, int, int, int);
void FUN_0005a650(QuadBatch *);
void FUN_0005a670(QuadBatch *, int count);
void FUN_000ed8c0(Vector<int> *, int count, EmptyTag);
void FUN_000ec204(Owner *);
}

static inline QuadBatch *NewBatch()
{
    void *memory = FUN_00000bcc(112);
    if (memory != 0)
        memory = FUN_0005a8ec(memory);
    return (QuadBatch *)memory;
}

static inline QuadBatch *Make(Owner *self, unsigned int n) { self->entries.begin[n].batch = NewBatch(); return self->entries.begin[n].batch; }
static inline void SetBatch(Owner *self, unsigned int n, QuadBatch *b) { self->entries.begin[n].batch = b; }
static inline QuadBatch *GetBatch(Owner *self, unsigned int n) { return self->entries.begin[n].batch; }

extern "C" Owner *FUN_000ebdfc(Owner *self)
{
    FUN_0001f06c(self);
    self->vtable = DAT_00307728;
    self->entries.begin = 0;
    self->entries.count = 0;
    self->entries.capacity = 0;
    FUN_000ed628(&self->entries, 16);
    self->second.begin = 0;
    self->second.count = 0;
    self->second.capacity = 0;
    self->table[0] = 0;
    self->table[1] = 0;
    self->table[2] = 0;
    self->table[3] = 0;
    self->table[4] = 0;
    self->table[5] = 0;
    for (int n = 0; n < 16; n++) {
        SetBatch(self, n, NewBatch());
        QuadBatch *b = GetBatch(self, n);
        FUN_0005a500(b, 0, 4, 1, 1, 0);
        FUN_0005a650(b);
        float grey = 128.0f;
        float alpha = 32.0f * 1.9921875f;
        for (int i = 0; i < 4; i++) {
            b->buf[b->idx][i].u = DAT_002c07b0[i].v[0];
            b->buf[b->idx][i].v = DAT_002c07b0[i].v[1];
            b->buf[b->idx][i].q = DAT_002c07b0[i].v[2];
            b->buf[b->idx][i].x = DAT_002c07f0[i].v[0];
            b->buf[b->idx][i].y = DAT_002c07f0[i].v[1];
            b->buf[b->idx][i].z = DAT_002c07f0[i].v[2];
            b->buf[b->idx][i].r = grey;
            b->buf[b->idx][i].g = grey;
            b->buf[b->idx][i].b = grey;
            b->buf[b->idx][i].a = alpha;
        }
        FUN_0005a670(b, 4);
    }
    FUN_000ed8c0(&self->second, self->second.count, EmptyTag());
    self->current = self->entries.begin;
    FUN_000ec204(self);
    self->alpha = 64.0f;
    return self;
}
