/* HSTMATCH module=hstp_trans_main.prx start=0x0005ee4c end=0x0005f0b0 symbol=FUN_0005ee4c lang=c++ */
/* Clone of src/eboot/vec_append_n_0005e05c.cpp: addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the elements are constructed through the allocator, without unused temporaries; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of agy1224s5; the source of vec_append_n_000d61fc.cpp with an element of three ints); exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Appends n copies of an element to a vector through a split buffer (1.6 times growth, then 1.5). */
#pragma inline_depth(8)
extern "C" void FUN_000043b4(void);
struct Flag { char v; Flag(char x) : v(x) {} };
struct True {};
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }
inline void *operator new(unsigned, void *p) { return p; }
struct Elem { int a0, a1, a2;
    Elem(const Elem &o) : a0(o.a0), a1(o.a1), a2(o.a2) {} };
struct Alloc {
    unsigned max_size() const { return 0xffffffffu / sizeof(Elem); }
    void construct(Elem *p, const Elem &x) { new (p) Elem(x); }
};
struct Vec { Elem *data; unsigned size; unsigned capacity; };
class Buf;
extern "C" {
void FUN_0005f744(Buf *buf, unsigned n, char f);
void FUN_0005f538(Buf *buf, int flag);
}
class Buf {
public:
    Elem *data;
    unsigned size;
    unsigned capacity;
    unsigned *alloc;
    unsigned start;
    Buf(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    void reserve(unsigned n, Flag f) { FUN_0005f744(this, n, f.v); }
    void reserve_flagged(unsigned n) { reserve(n, Flag(0)); }
    void reserve(unsigned n) { reserve_flagged(n); }
};
inline unsigned MaxSize() { return Alloc().max_size(); }
static inline unsigned Grow(Vec *v, unsigned need)
{
    const unsigned ms = MaxSize();
    unsigned cap = v->capacity;
    if (ms - cap < need)
        FUN_000043b4();
    if (cap < ms / 3)
        return cap + Max((cap + 1) * 3 / 5, need);
    if (cap < ms / 3 * 2)
        return cap + Max((cap + 1) / 2, need);
    return ms;
}
inline void FillN(Buf *buf, Elem *p, unsigned n, const Elem &x, True)
{
    for (; n != 0; --n, ++p, ++buf->size)
        Alloc().construct(p, x);
}
inline void MoveBackward(Buf *buf, Elem *first, Elem *last, True)
{
    Elem *dst = buf->data + buf->start;
    while (first < last) {
        --last;
        --dst;
        Alloc().construct(dst, *last);
        --buf->start;
        ++buf->size;
    }
}
extern "C" void FUN_0005ee4c(Vec *v, unsigned n, const Elem &x)
{
    Buf buf(&v->capacity);
    buf.reserve(Grow(v, v->size + n - v->capacity));
    buf.start = v->size;
    FillN(&buf, buf.data + buf.start + buf.size, n, x, True());
    Elem *old = v->data;
    MoveBackward(&buf, old, old + v->size, True());
    Swap(v->capacity, buf.capacity);
    Swap(v->data, buf.data);
    Swap(v->size, buf.size);
    FUN_0005f538(&buf, -1);
}
