/* HSTMATCH module=hstp_trans_main.prx start=0x00154eb0 end=0x00155194 symbol=FUN_00154eb0 lang=c++ */
/* Clone of src/eboot/vec_append_n_001495c8.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Vector of 48-byte records: append n copies of x through the split buffer, as in vec_append_n_00166244.cpp with
   another element type. */
#pragma inline_depth(8)
extern "C" void FUN_000043b4(void);
inline void *operator new(unsigned, void *p) { return p; }
struct Flag { char v; Flag(char x) : v(x) {} };
struct False {};
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }
struct Elem {
    float a, b, c, d, e;
    int unk14, unk18, unk1c, unk20;
    unsigned char unk24;
    int unk28;
    Elem(const Elem &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), unk14(o.unk14), unk18(o.unk18), unk1c(o.unk1c), unk20(o.unk20), unk24(o.unk24), unk28(o.unk28) {}
} __attribute__((aligned(16)));
struct Alloc {
    unsigned max_size() const { return 0xffffffffu / sizeof(Elem); }
    void construct(Elem *p, const Elem &x) { new (p) Elem(x); }
};
struct Vec { Elem *data; unsigned size; unsigned capacity; };
class Buf;
extern "C" {
void FUN_00156c40(Buf *buf, unsigned n, char f);
void FUN_0015631c(Buf *buf, int flag);
}
class Buf {
public:
    Elem *data;
    unsigned size;
    unsigned capacity;
    unsigned *alloc;
    unsigned start;
    Buf(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    void reserve(unsigned n, Flag f) { FUN_00156c40(this, n, f.v); }
    void reserve_flagged(unsigned n) { reserve(n, Flag(0)); }
    void reserve(unsigned n) { reserve_flagged(n); }
    void construct_at_end(unsigned n, const Elem &x, False) {
        Elem *p = data + start + size;
        for (; n != 0; --n) {
            Alloc().construct(p, x);
            ++p;
            ++size;
        }
    }
    void move_in_front(Elem *first, Elem *last, False) {
        Elem *d = data + start;
        while (first < last) {
            --last;
            Alloc().construct(--d, *last);
            --start;
            ++size;
        }
    }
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
extern "C" void FUN_00154eb0(Vec *v, unsigned n, const Elem &x)
{
    Buf buf(&v->capacity);
    buf.reserve(Grow(v, v->size + n - v->capacity));
    buf.start = v->size;
    buf.construct_at_end(n, x, False());
    buf.move_in_front(v->data, v->data + v->size, False());
    Swap(v->capacity, buf.capacity);
    Swap(v->data, buf.data);
    Swap(v->size, buf.size);
    FUN_0015631c(&buf, -1);
}
