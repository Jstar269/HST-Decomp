/* HSTMATCH module=hstp_trans_main.prx start=0x0026b69c end=0x0026c178 symbol=FUN_0026b69c lang=c++ */
/* Reconstruction by an AI agent: port of cdeque_insert_range_0025b1ec.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator and the deque come from hst/circular_deque.h, where the iterator is built from a position and its deque; Distance() is the library's distance() by value over operator-, and the iterator's constructor in hst/circular_deque.h works from one copy of the block pointer; exact match verified; names and types await human review. Probably an instance of a container template of CodeWarrior's C++ library; nothing in the game names it. */
/* Circular deque (the shape of the compiler library's cdeque) of 4-byte elements (pointers): insert(position, first, last,
   forward_iterator_tag) for a cdeque iterator range. n = distance; if size()+n fits the
   capacity, shift the shorter side (front: push the head of [first,last) / old front elements in front of
   begin(), copy the rest; back: the mirror image with copy_backward); otherwise grow into a temporary cdeque
   (capacity from 0x192a3c), copy [begin,pos) + [first,last) + [pos,end) with const_iterators, swap, destroy.
   Iterator {ptr, beg, first, end}; names provisional. */
#include "hst/vec_reserve.h"
#include "hst/circular_deque.h"

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_00000a00(void *p);
void FUN_0000d530(void); /* abort */
extern char DAT_002dad78[]; /* "Memory allocation failure" */
}
#pragma inline_depth(8)

struct Obj_0025b1ec;
typedef Obj_0025b1ec *T;

inline void Error(const char *msg)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, msg);
    FUN_0000d530();
}
struct Alloc {
    T *allocate(unsigned n)
    {
        T *p = (T *)FUN_00000bcc(n * sizeof(T));
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002dad78);
            FUN_0000d530();
        }
        return p;
    }
    void construct(T *p, const T &v) { new (p) T(v); }
};

struct Cdeque;
extern "C" {
void FUN_0026af40(Cdeque *self); /* clear */
unsigned FUN_0026c7e4(const Cdeque *self, unsigned n); /* grow-to capacity */
}
struct Cdeque : CircularDeque<T> {
    ~Cdeque()
    {
        if (data_) {
            FUN_0026af40(this);
            FUN_00000a00(data_);
        }
    }
};
typedef Cdeque::Iterator Iter;
typedef Cdeque::ConstIterator CIter;

struct InTag {};
struct FwdTag : InTag {};

extern "C" void FUN_0026b69c(Cdeque *self, Iter position, CIter first, CIter last, FwdTag)
{
    unsigned n = (unsigned)Distance(first, last);
    if (n == 0)
        return;
    Alloc a;
    unsigned cap0 = self->capacity();
    unsigned need = self->size();
    need += n;
    if (need <= cap0) {
        Iter i = self->begin();
        unsigned pb = (unsigned)(position - i);
        unsigned pe = self->size() - pb;
        if (pb < pe) {
            if (pb < n) {
                first += n - pb;
                CIter m = first;
                for (unsigned j = pb; j < n; ++j) {
                    --i;
                    --m;
                    a.construct(i.ptr, *m);
                    self->start_ = i.ptr - self->data_;
                    ++self->size_;
                }
            }
            unsigned c = Min(pb, n);
            for (unsigned j = 0; j < c; ++j) {
                --i;
                a.construct(i.ptr, i[n]);
                self->start_ = i.ptr - self->data_;
                ++self->size_;
            }
            i += n;
            if (n < pb)
                i = Copy(i + n, i + pb, i);
            Copy(first, last, i);
        } else {
            i = self->end();
            if (pe < n) {
                last = first + pe;
                CIter m = last;
                for (unsigned j = pe; j < n; ++j, ++i, ++m) {
                    a.construct(i.ptr, *m);
                    ++self->size_;
                }
            }
            unsigned c = Min(pe, n);
            for (unsigned j = 0; j < c; ++j, ++i) {
                a.construct(i.ptr, i[-n]);
                ++self->size_;
            }
            i -= n;
            if (n < pe)
                i = CopyBackward(i - pe, i - n, i);
            CopyBackward(first, last, i);
        }
    } else {
        unsigned cap = FUN_0026c7e4(self, self->size() + n);
        Cdeque tmp;
        tmp.data_ = a.allocate(cap + 1);
        tmp.cap_ = cap + 1;
        T *p = tmp.data_;
        CIter j = self->begin();
        for (; j < position; ++j, ++p, ++tmp.size_)
            a.construct(p, *j);
        for (; n > 0; --n, ++p, ++tmp.size_, ++first)
            a.construct(p, *first);
        CIter e = self->end();
        for (; j < e; ++j, ++p, ++tmp.size_)
            a.construct(p, *j);
        tmp.swap(*self);
    }
}
