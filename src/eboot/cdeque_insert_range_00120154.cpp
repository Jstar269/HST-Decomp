/* HSTMATCH module=EBOOT.BIN start=0x00120154 end=0x00120cc8 symbol=FUN_00120154 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6; the text of cdeque_insert_range_001918f4.cpp with another element type and the growth inline); exact match verified; names and types await human review. Looks like a container or algorithm template of the C++ library; origin not proven. MATCH-PENDING matching idiom: cbegin() reads the data pointer once through an inline that takes a const reference, and the copy loop starts from a copy of its result. */
/* Circular deque (the shape of the compiler library's cdeque) of 4-byte numbers: insert(position, first, last,
   forward_iterator_tag) for a range of cdeque iterators. n = distance; if size()+n fits the
   capacity, shift the shorter side (front: push the head of [first,last) / old front elements in front of
   begin(), copy the rest; back: the mirror image with copy_backward); otherwise grow (doubling, at most
   max_size) into a temporary cdeque, copy [begin,pos) + [first,last) + [pos,end) with const_iterators, swap, destroy.
   Iterator {ptr, beg, first, end}; names provisional. */
extern "C" {
struct Reent_00120154 { int pad[3]; void *err; };
Reent_00120154 *FUN_0000fe3c(void);
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_0000d518(void);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *p);
extern char DAT_002da188[]; /* "cdeque max_size error" */
extern char DAT_0033b492;
extern unsigned DAT_002c1330;
extern char DAT_002c1354[]; /* "Memory allocation failure" */
}
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }

typedef int T;

struct Iter {
    T *ptr;
    T *beg;
    T *first;
    T *end;
    Iter(T *p, T *b, T *e, T *f) : ptr(p), beg(b), first(f), end(e) {}
    Iter(const Iter &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    T &operator*() const { return *ptr; }
    Iter &operator++()
    {
        if (++ptr == end)
            ptr = beg;
        return *this;
    }
    Iter &operator--()
    {
        if (ptr == beg)
            ptr = end;
        --ptr;
        return *this;
    }
    Iter &operator+=(int n)
    {
        int cap = end - beg;
        n += ptr - beg;
        if (n < 0)
            n += cap;
        else if (n >= cap)
            n -= cap;
        ptr = beg + n;
        return *this;
    }
    Iter &operator-=(int n) { return *this += -n; }
    Iter operator+(int n) const { return Iter(*this) += n; }
    Iter operator-(int n) const { return Iter(*this) -= n; }
    T &operator[](int n) const { return *(*this + n); }
};
inline int operator-(const Iter &x, const Iter &y)
{
    T *f = x.first;
    int d = x.ptr - y.ptr;
    if (x.ptr >= f) {
        if (y.ptr < f)
            d -= x.end - x.beg;
    } else {
        if (y.ptr >= f)
            d += x.end - x.beg;
    }
    return d;
}
inline bool operator!=(const Iter &x, const Iter &y) { return x.ptr != y.ptr; }
/* The pointer behind a reference. */
static inline T *Value(T *const &v) { return v; }

struct CIter {
    T *ptr;
    T *beg;
    T *first;
    T *end;
    CIter(const CIter &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    CIter(T *p, T *b, T *e, T *f) : ptr(p), beg(b), first(f), end(e) {}
    CIter(const Iter &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    T &operator*() const { return *ptr; }
    CIter &operator++()
    {
        if (++ptr == end)
            ptr = beg;
        return *this;
    }
    CIter &operator--()
    {
        if (ptr == beg)
            ptr = end;
        --ptr;
        return *this;
    }
    CIter &operator+=(int n)
    {
        int cap = end - beg;
        n += ptr - beg;
        if (n < 0)
            n += cap;
        else if (n >= cap)
            n -= cap;
        ptr = beg + n;
        return *this;
    }
    CIter operator+(int n) const { return CIter(*this) += n; }
};
inline int operator-(const CIter &x, const CIter &y)
{
    T *p = x.ptr;
    T *b = x.beg;
    T *e = x.end;
    T *q = y.ptr;
    T *f = x.first;
    int d = p - q;
    if (p >= f) {
        if (q < f)
            d -= e - b;
    } else {
        if (q >= f)
            d += e - b;
    }
    return d;
}
inline bool operator!=(const CIter &x, const CIter &y) { return x.ptr != y.ptr; }
inline bool operator<(const CIter &x, const CIter &y)
{
    if (x.ptr >= x.first) {
        if (y.ptr < x.first)
            return true;
    } else {
        if (y.ptr >= x.first)
            return false;
    }
    return x.ptr < y.ptr;
}

template <class U> inline const U &Min(const U &a, const U &b) { return b < a ? b : a; }
template <class U> inline void Swap(U &a, U &b)
{
    U t = a;
    a = b;
    b = t;
}
template <class I, class O> inline O Copy(I first, I last, O result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}
template <class I, class O> inline O CopyBackward(I first, I last, O result)
{
    while (last != first)
        *--result = *--last;
    return result;
}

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
        if (p == 0) {
            FUN_0000f3e8(FUN_0000fe3c()->err, DAT_002c1354);
            FUN_0000d518();
        }
        return p;
    }
    void construct(T *p, const T &v) { new (p) T(v); }
};

struct Cdeque;
extern "C" {
void FUN_0011debc(Cdeque *self);                       /* clear */
}
struct Cdeque {
    unsigned cap_;
    unsigned size_;
    unsigned start_;
    T *data_;
    Cdeque() : cap_(0), size_(0), start_(0), data_(0) {}
    ~Cdeque()
    {
        if (data_) {
            FUN_0011debc(this);
            FUN_00000a00(data_);
        }
    }
    unsigned size() const { return size_; }
    unsigned capacity() const { return cap_ == 0 ? 0 : cap_ - 1; }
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
    Iter begin() { return Iter(data_ + start_, data_, data_ + cap_, data_ + start_); }
    CIter cbegin() { return CIter(Value(data_) + start_, data_, data_ + cap_, data_ + start_); }
    Iter end() { unsigned i = cap_ != 0 ? (start_ + size_) % cap_ : 0; return Iter(data_ + i, data_, data_ + cap_, data_ + start_); }
    void swap(Cdeque &x)
    {
        if (this != &x) {
            Swap(cap_, x.cap_);
            Swap(size_, x.size_);
            Swap(start_, x.start_);
            Swap(data_, x.data_);
        }
    }
};

struct InTag {};
struct FwdTag : InTag {};

extern "C" void FUN_00120154(Cdeque *self, Iter position, CIter first, CIter last, FwdTag)
{
    unsigned n = (unsigned)(last - first);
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
        unsigned cap = self->grow(self->size() + n);
        Cdeque tmp;
        tmp.data_ = a.allocate(cap + 1);
        tmp.cap_ = cap + 1;
        T *p = tmp.data_;
        CIter j = CIter(self->cbegin());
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
