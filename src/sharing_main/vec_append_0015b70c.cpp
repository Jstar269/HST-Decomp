/* HSTMATCH module=hstp_trans_main.prx start=0x0015b70c end=0x0015b948 symbol=FUN_0015b70c lang=c++ */
/* Clone of src/eboot/vec_append_0014f70c.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Container append of n copies of *value through a local split buffer: grow, reserve, fill, move the old
   elements in front, clear the old storage, swap buffers; the buffer's destructor (0x14fa2c) frees the old
   block. Names provisional. */
extern "C" {
void FUN_000043b4(void);
void *FUN_00011090(void *dst, const void *src, unsigned n);
void *FUN_000114c0(void *p, int c, unsigned n);
}
/* Empty tag type (an int2type-style dispatch tag). Each by-value tag temporary reserves a phantom
   4-byte frame slot; the four tags (reserve, fill, move, clear) produce the retail 96-byte frame. */
struct E {};
struct Pair {
    int first;
    int second;
    Pair(const Pair &o) : first(o.first), second(o.second) {}
};
class SplitBuffer;
extern "C" void FUN_0015ba2c(SplitBuffer *, int);
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }
inline int Distance(Pair *const &a, Pair *const &b) { return b - a; }

inline void Move(Pair *dst, Pair *src, unsigned bytes, E) { FUN_00011090(dst, src, bytes); FUN_000114c0(src, 0, bytes); }
struct Vec { Pair *data; int size; unsigned capacity; };
inline void Clear(Vec *v, E) { v->size = 0; }
class SplitBuffer {
public:
    Pair *data;
    int size;
    unsigned capacity;
    unsigned *alloc;
    int start;
    SplitBuffer(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    ~SplitBuffer() { FUN_0015ba2c(this, -1); }
};
inline void *operator new(unsigned, void *p) { return p; }
extern "C" void FUN_0015babc(SplitBuffer *buf, unsigned n, E f);
inline void Reserve2(SplitBuffer *b, unsigned n, E f) { FUN_0015babc(b, n, f); }
inline void Reserve(SplitBuffer *b, unsigned n) { Reserve2(b, n, E()); }
inline void FillN(SplitBuffer *b, int n, const Pair &x, E)
{
    Pair *p = b->data + b->start + b->size;
    for (; n != 0; --n) {
        new (p) Pair(x);
        ++p;
        ++b->size;
    }
}
static inline unsigned Grow(Vec *v, unsigned need)
{
    unsigned cap = v->capacity;
    if (0x1fffffff - cap < need)
        FUN_000043b4();
    if (cap < 0x0aaaaaaa)
        return cap + Max((cap + 1) * 3 / 5, need);
    if (cap < 0x15555554)
        return cap + Max((cap + 1) / 2, need);
    return 0x1fffffff;
}
extern "C" void FUN_0015b70c(Vec *v, int n, const Pair *value)
{
    SplitBuffer buf(&v->capacity);
    unsigned need = v->size + n - v->capacity;
    Reserve(&buf, Grow(v, need));
    buf.start = v->size;
    FillN(&buf, n, *value, E());
    Pair *old = v->data;
    int count = Distance(old, old + v->size);
    buf.start -= count;
    Move(buf.data + buf.start, old, count * sizeof(Pair), E());
    buf.size += count;
    Clear(v, E());
    Swap(v->capacity, buf.capacity);
    Swap(v->data, buf.data);
    Swap(v->size, buf.size);
}
