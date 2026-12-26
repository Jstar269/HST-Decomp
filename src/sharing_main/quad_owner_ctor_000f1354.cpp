/* HSTMATCH module=hstp_trans_main.prx start=0x000f1354 end=0x000f16b0 symbol=FUN_000f1354 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern const char DAT_002cc5d8[];
extern const char DAT_002cc5c8[];
extern const char DAT_002cc5bc[];
extern const char DAT_002cc620[];
extern const char DAT_002cc610[];
extern const char DAT_002cc604[];
void FUN_000f16b0(const char *, ...);
extern void *DAT_003b09f4[];
extern Vec4 DAT_002d0a20[4];    /* texture corners */
extern Vec4 DAT_002d0a60[4];    /* positions */
void FUN_0001ec44(Base *);
void FUN_000f2cf0(Vector<Entry> *, int count);
void *FUN_00000bcc(unsigned int size);
QuadBatch *FUN_0005b6bc(void *);
void FUN_0005b224(QuadBatch *, int, int capacity, int, int, int);
void FUN_0005b3a0(QuadBatch *);
void FUN_0005b3fc(QuadBatch *, int count);
void FUN_000f2f88(Vector<int> *, int count, EmptyTag);
void FUN_000f17f4(Owner *);
}

#define HST_ASSERT_146(cond) do { if (!(cond)) { FUN_000f16b0(DAT_002cc5d8, DAT_002cc5c8, DAT_002cc5bc, 146); for (;;) {} } } while (0)
#define HST_ASSERT_154(cond) do { if (!(cond)) { FUN_000f16b0(DAT_002cc620, DAT_002cc610, DAT_002cc604, 154); for (;;) {} } } while (0)

static inline QuadBatch *NewBatch()
{
    void *memory = FUN_00000bcc(112);
    if (memory != 0)
        memory = FUN_0005b6bc(memory);
    return (QuadBatch *)memory;
}

static inline void SetBatch(Owner *self, unsigned int n, QuadBatch *b) { self->entries.begin[n].batch = b; }
static inline QuadBatch *GetBatch(Owner *self, unsigned int n) { return self->entries.begin[n].batch; }

extern "C" Owner *FUN_000f1354(Owner *self)
{
    FUN_0001ec44(self);
    self->vtable = DAT_003b09f4;
    self->entries.begin = 0;
    self->entries.count = 0;
    self->entries.capacity = 0;
    FUN_000f2cf0(&self->entries, 16);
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
        FUN_0005b224(b, 0, 4, 1, 1, 0);
        FUN_0005b3a0(b);
        float grey = 128.0f;
        float alpha = 32.0f * 1.9921875f;
        for (int i = 0; i < 4; i++) {
            b->buf[b->idx][i].u = DAT_002d0a20[i].v[0];
            b->buf[b->idx][i].v = DAT_002d0a20[i].v[1];
            b->buf[b->idx][i].q = DAT_002d0a20[i].v[2];
            HST_ASSERT_146(i < b->cap);
            b->buf[b->idx][i].x = DAT_002d0a60[i].v[0];
            b->buf[b->idx][i].y = DAT_002d0a60[i].v[1];
            b->buf[b->idx][i].z = DAT_002d0a60[i].v[2];
            HST_ASSERT_154(i < b->cap);
            b->buf[b->idx][i].r = grey;
            b->buf[b->idx][i].g = grey;
            b->buf[b->idx][i].b = grey;
            b->buf[b->idx][i].a = alpha;
        }
        FUN_0005b3fc(b, 4);
    }
    FUN_000f2f88(&self->second, self->second.count, EmptyTag());
    self->current = self->entries.begin;
    FUN_000f17f4(self);
    self->alpha = 64.0f;
    return self;
}
