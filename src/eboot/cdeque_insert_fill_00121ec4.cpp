/* HSTMATCH module=EBOOT.BIN start=0x00121ec4 end=0x00122888 symbol=FUN_00121ec4 lang=c++ */
/* Reconstruction by an AI agent: the text of cdeque_insert_fill_001210e4.cpp, a second instance of it, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator and the deque come from hst/circular_deque.h, where the iterator is built from a position and its deque; exact match verified; names and types await human review. Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Circular deque (the shape of the compiler library's cdeque) of 4-byte elements: insert(position, n, x) (fill insert; resize()
   calls it with end()). If size() + n fits capacity(), open the gap on the shorter side (front:
   construct copies of x / the first min(pb, n) old elements in front of begin(), shift [begin+n, begin+pb)
   down, fill the rest; back: the mirror image with copy_backward and a backward fill); x is first copied when
   it lies inside the buffer. Otherwise grow into a temporary cdeque, copy [begin,pos) + n copies of x +
   [pos,end), swap, destroy. Iterator {ptr, beg, first, end}; names provisional. */
#include "hst/vec_reserve.h"
#include "hst/circular_deque.h"

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_00000a00(void *p);
extern char DAT_002da188[]; /* "cdeque max_size error" */
extern char DAT_002c1354[]; /* "Memory allocation failure" */
extern char DAT_0033b492;
extern unsigned DAT_002c1330;
}
#pragma inline_depth(8)

typedef int T;

inline void Error(const char *msg)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, msg);
    FUN_0000d518();
}
struct Alloc {
    unsigned max_size() const { return 0x3fffffff; }
    T *allocate(unsigned n)
    {
        T *p = (T *)FUN_00000bcc(n * sizeof(T));
        if (p == 0)
            Error(DAT_002c1354);
        return p;
    }
    void construct(T *p, const T &v) { new (p) T(v); }
};

struct Cdeque;
extern "C" {
void FUN_0011debc(Cdeque *self); /* clear */
}
struct Cdeque : CircularDeque<T> {
    ~Cdeque()
    {
        if (data_) {
            FUN_0011debc(this);
            FUN_00000a00(data_);
        }
    }
    unsigned max_size() const
    {
        if (!DAT_0033b492) {
            DAT_002c1330 = Alloc().max_size();
            --DAT_002c1330;
            DAT_0033b492 = 1;
        }
        return DAT_002c1330;
    }
    static unsigned grow2(unsigned c, unsigned n, unsigned ms)
    {
        while (n > c)
            c = c < ms / 2 ? c * 2 : ms;
        return c;
    }
    unsigned grow(unsigned n) const
    {
        unsigned ms = max_size();
        if (n > ms)
            Error(DAT_002da188);
        return grow2(cap_ ? cap_ - 1 : 1, n, ms);
    }
};
typedef Cdeque::Iterator Iter;
typedef Cdeque::ConstIterator CIter;

extern "C" void FUN_00121ec4(Cdeque *self, Iter position, unsigned n, const T &x)
{
    Alloc a;
    if (n == 0)
        return;
    if (self->size_ + n <= self->capacity()) {
        Iter b = self->begin();
        unsigned pb = (unsigned)(position - b);
        unsigned pe = self->size_ - pb;
        const T &xr = (self->data_ <= &x && &x < self->data_ + self->cap_) ? T(x) : x;
        if (pb < pe) {
            for (unsigned i = pb; i < n; ++i) {
                --b;
                a.construct(&*b, xr);
                self->start_ = b.ptr - self->data_;
                ++self->size_;
            }
            unsigned m = Min(pb, n);
            for (unsigned i = 0; i < m; ++i) {
                --b;
                a.construct(&*b, *(b + n));
                self->start_ = b.ptr - self->data_;
                ++self->size_;
            }
            b += n;
            if (n < pb)
                b = Copy(b + n, b + pb, b);
            for (; m > 0; ++b, --m)
                *b = xr;
        } else {
            b = self->end();
            for (unsigned k = pe; k < n; ++k, ++b) {
                a.construct(&*b, xr);
                ++self->size_;
            }
            unsigned m = Min(pe, n);
            for (unsigned k = 0; k < m; ++k, ++b) {
                a.construct(&*b, b[-(int)n]);
                ++self->size_;
            }
            b -= n;
            if (n < pe)
                b = CopyBackward(b - pe, b - n, b);
            for (; m > 0; --m)
                *--b = xr;
        }
    } else {
        unsigned c = self->grow(self->size_ + n);
        Cdeque tmp;
        tmp.data_ = a.allocate(c + 1);
        tmp.cap_ = c + 1;
        T *p = tmp.data_;
        CIter i = self->begin();
        for (; i < position; ++i, ++p, ++tmp.size_)
            a.construct(p, *i);
        for (; n > 0; --n, ++tmp.size_, ++p)
            a.construct(p, x);
        for (Iter e = self->end(); i < e; ++i, ++p, ++tmp.size_)
            a.construct(p, *i);
        tmp.swap(*self);
    }
}
