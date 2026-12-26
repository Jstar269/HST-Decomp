/* HSTMATCH module=hstp_trans_main.prx start=0x002908f4 end=0x00290c88 symbol=FUN_002908f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6; split-buffer append recipe of src/eboot/vec_append_n_0006d2b0.cpp; the 40-byte record of vec_assign_fill_002904c0.cpp); exact match verified; names and types await human review. */
#pragma inline_depth(8)
extern "C" void FUN_000043b4(void);
struct Flag { char v; Flag(char x) : v(x) {} };
struct True {};
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }
inline void *operator new(unsigned, void *p) { return p; }
class C_0028fb18 {
public:
    virtual ~C_0028fb18();
    short unk04, unk06, unk08, unk0a, unk0c, unk0e, unk10;
    char unk12[10];
    char unk1c[9];
    unsigned char unk25;
    short unk26;
};
struct Alloc {
    unsigned max_size() const { return 0xffffffffu / sizeof(C_0028fb18); }
};
struct Vec { C_0028fb18 *data; unsigned size; unsigned capacity; };
class Buf;
extern "C" {
void FUN_00290fcc(Buf *buf, unsigned n, char f);
void FUN_00290e24(Buf *buf, int flag);
}
class Buf {
public:
    C_0028fb18 *data;
    unsigned size;
    unsigned capacity;
    unsigned *alloc;
    unsigned start;
    Buf(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    void reserve(unsigned n, Flag f) { FUN_00290fcc(this, n, f.v); }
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
inline void FillN(Buf *buf, C_0028fb18 *p, unsigned n, const C_0028fb18 &x, True)
{
    Alloc();
    for (; n != 0; --n, ++p, ++buf->size)
        new (p) C_0028fb18(x);
}
inline void MoveBackward(Buf *buf, C_0028fb18 *first, C_0028fb18 *last, True)
{
    Alloc();
    C_0028fb18 *dst = buf->data + buf->start;
    while (first < last) {
        --last;
        --dst;
        new (dst) C_0028fb18(*last);
        --buf->start;
        ++buf->size;
    }
}
extern "C" void FUN_002908f4(Vec *v, unsigned n, const C_0028fb18 &x)
{
    Buf buf(&v->capacity);
    buf.reserve(Grow(v, v->size + n - v->capacity));
    buf.start = v->size;
    FillN(&buf, buf.data + buf.start + buf.size, n, x, True());
    C_0028fb18 *old = v->data;
    MoveBackward(&buf, old, old + v->size, True());
    Swap(v->capacity, buf.capacity);
    Swap(v->data, buf.data);
    Swap(v->size, buf.size);
    FUN_00290e24(&buf, -1);
}
