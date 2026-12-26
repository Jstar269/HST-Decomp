/* HSTMATCH module=hstp_trans_main.prx start=0x00155278 end=0x0015552c symbol=FUN_00155278 lang=c++ */
/* Clone of src/eboot/vec_append_n_00149990.cpp (hstclone.py tag s10181937g11r1s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Same split-buffer append as src/eboot/vec_append_n_000c1b1c.cpp (recipe of vec_append_n_002374f4.cpp), 48-byte element (int id, 12-byte alignment gap, seven floats, 4-byte tail; explicit copy ctor copies only id and the floats, which is why retail's copy skips +4..+0xc and +0x2c); max_size 0x05555555.
   The frame only comes out with a by-value empty `True` on each inlined helper (8-byte slot) plus a bare
   `Alloc();` opening it (the 4-byte slot that moves the Max() temporaries to retail's 0x38/0x34/0x30).
   Names provisional. */
/* Vector of 80-byte elements: append n copies of x through the split-buffer idiom of
   src/eboot/vec_append_n_002374f4.cpp, with both helpers inlined. Retail's frame only comes out when each inlined
   helper takes a by-value empty `True` (which reserves a never-written 8-byte slot) AND opens with a bare
   `Alloc();` statement (the extra 4-byte slot that moves the Max() temporaries from 0x3c/0x38/0x34 down to
   retail's 0x38/0x34/0x30; without it the code is word-for-word right and only the slot offsets differ). The grow
   policy is the family's: max_size 0x03333333 = 0xffffffff/80, thirds at 0x01111111/0x02222222, +3/5 then +1/2.
   The old elements are moved backwards one element at a time, decrementing `start` and incrementing `size` as it
   goes, so each pass re-reads both counters from the frame. Names provisional. */
#pragma inline_depth(8)
extern "C" void FUN_000043b4(void);
struct Flag { char v; Flag(char x) : v(x) {} };
struct True {};
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }
inline void *operator new(unsigned, void *p) { return p; }
struct Elem { int id; char pad[12]; float v[7]; char tail[4];
    Elem(const Elem &o) : id(o.id)
    { v[0]=o.v[0]; v[1]=o.v[1]; v[2]=o.v[2]; v[3]=o.v[3]; v[4]=o.v[4]; v[5]=o.v[5]; v[6]=o.v[6]; } };
struct Alloc {
    unsigned max_size() const { return 0xffffffffu / sizeof(Elem); }
};
struct Vec { Elem *data; unsigned size; unsigned capacity; };
class Buf;
extern "C" {
void FUN_00156b98(Buf *buf, unsigned n, char f);
void FUN_001562b0(Buf *buf, int flag);
}
class Buf {
public:
    Elem *data;
    unsigned size;
    unsigned capacity;
    unsigned *alloc;
    unsigned start;
    Buf(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    void reserve(unsigned n, Flag f) { FUN_00156b98(this, n, f.v); }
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
    Alloc();
    for (; n != 0; --n, ++p, ++buf->size)
        new (p) Elem(x);
}
inline void MoveBackward(Buf *buf, Elem *first, Elem *last, True)
{
    Alloc();
    Elem *dst = buf->data + buf->start;
    while (first < last) {
        --last;
        --dst;
        new (dst) Elem(*last);
        --buf->start;
        ++buf->size;
    }
}
extern "C" void FUN_00155278(Vec *v, unsigned n, const Elem &x)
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
    FUN_001562b0(&buf, -1);
}
