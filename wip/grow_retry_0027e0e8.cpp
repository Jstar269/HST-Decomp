/* HSTMATCH module=EBOOT.BIN start=0x0027e0e8 end=0x0027e3dc symbol=FUN_0027e0e8 lang=c++ */
inline void *operator new(unsigned, void *p) { return p; }
struct Quad { unsigned char a, b, c, d; };
struct Elem { char bytes[100]; Quad tail; Elem() {} };
struct Vec { Elem *data; unsigned size; unsigned cap; };
extern "C" void FUN_000043b4();
extern "C" void FUN_0027e614(Vec *, unsigned, signed char);
extern "C" void FUN_0027e584(Vec *, int);
static inline const unsigned &Max(const unsigned &a, const unsigned &b)
{
    return a < b ? b : a;
}
// 179/189 words; 184 differ. The element copy follows the adjacent
// 0x0027dfac reconstruction, but vector types duplicate existing sources
// and temporary-buffer/helper lifetimes still differ.
static inline unsigned Grow(unsigned cap, unsigned need)
{
    const unsigned limit = 0x2762762;
    if (limit - cap < need)
        FUN_000043b4();
    if (cap < 0xd20d20)
        return cap + Max(((cap + 1) * 3) / 5, need);
    if (cap < 0x1a41a40)
        return cap + Max((cap + 1) / 2, need);
    return limit;
}
extern "C" void FUN_0027e0e8(Vec *self, int count, const Elem *value)
{
    Vec tmp;
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    FUN_0027e614(&tmp, Grow(self->cap, self->size + count - self->cap), 0);
    unsigned saved = self->size;
    Elem *dst = tmp.data + saved + tmp.size;
    while (count != 0) {
        if (dst)
            new (dst) Elem(*value);
        ++dst;
        ++tmp.size;
        --count;
    }
    Elem *first = self->data;
    Elem *last = self->data + self->size;
    dst = tmp.data + saved;
    while (first < last) {
        --dst;
        --last;
        if (dst)
            new (dst) Elem(*last);
        --saved;
        ++tmp.size;
    }
    unsigned cap = self->cap;
    self->cap = tmp.cap;
    tmp.cap = cap;
    Elem *data = self->data;
    self->data = tmp.data;
    tmp.data = data;
    unsigned size = self->size;
    self->size = tmp.size;
    tmp.size = size;
    FUN_0027e584(&tmp, -1);
}
// near miss from lane terraflex-20261205 (unreviewed)
