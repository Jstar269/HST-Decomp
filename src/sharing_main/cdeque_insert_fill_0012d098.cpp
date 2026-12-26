/* HSTMATCH module=hstp_trans_main.prx start=0x0012d098 end=0x0012da5c symbol=FUN_0012d098 lang=c++ */
/* Reconstruction by an AI agent: the text of cdeque_insert_fill_001210e4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. Looks like a container or algorithm template of the C++ library; origin not proven. MATCH-PENDING matching idiom: begin() and cbegin() read the data pointer once through an inline that takes a const reference, and the copy loop starts from a copy of its result. */
/* Circular deque (the shape of the compiler library's cdeque) of 4-byte elements: insert(position, n, x) (fill insert; resize()
   calls it with end()). If size() + n fits capacity(), open the gap on the shorter side (front:
   construct copies of x / the first min(pb, n) old elements in front of begin(), shift [begin+n, begin+pb)
   down, fill the rest; back: the mirror image with copy_backward and a backward fill); x is first copied when
   it lies inside the buffer. Otherwise grow into a temporary cdeque, copy [begin,pos) + n copies of x +
   [pos,end), swap, destroy. Iterator {ptr, beg, first, end}; names provisional. */
extern "C" {
struct Reent { int pad[3]; void *err; };
Reent *FUN_0000fe3c(void);
int FUN_0000f3e8(void *stream, const char *format, ...);
void FUN_0000d530(void);
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *p);
extern char DAT_00381168[]; /* "cdeque max_size error" */
extern char DAT_002d1734[]; /* "Memory allocation failure" */
extern char DAT_003e47d2;
extern unsigned DAT_002d1710;
}
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }

typedef int T;

/* The pointer behind a reference. */
static inline T *Value(T *const &v) { return v; }

template <class U> inline const U &min(const U &a, const U &b) { return b < a ? b : a; }

template <int C> struct It {
    T *ptr;
    T *beg;
    T *first;
    T *end;
    It() {}
    It(T *p, T *b, T *e, T *f) : ptr(p), beg(b), first(f), end(e) {}
    It(const It<0> &i) : ptr(i.ptr), beg(i.beg), first(i.first), end(i.end) {}
    It(const It<1> &i) : ptr(i.ptr), beg(i.beg), first(i.first), end(i.end) {}
    T &operator*() const { return *ptr; }
    It &operator++()
    {
        if (++ptr == end)
            ptr = beg;
        return *this;
    }
    It &operator--()
    {
        if (ptr == beg)
            ptr = end;
        --ptr;
        return *this;
    }
    It &operator+=(int n)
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
    It operator+(int n) const { return It(*this) += n; }
    T &operator[](int n) const { return *(*this + n); }
    It &operator-=(int n) { return *this += -n; }
    It operator-(int n) const { return It(*this) -= n; }
};
typedef It<0> Iter;
typedef It<1> CIter;
template <int A, int B> inline int operator-(const It<A> &x, const It<B> &y)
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

template <int A, int B> inline bool operator!=(const It<A> &x, const It<B> &y) { return x.ptr != y.ptr; }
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

template <class I, class O> inline O copy(I first, I last, O result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}
template <class I, class O> inline O copy_backward(I first, I last, O result)
{
    while (last != first)
        *--result = *--last;
    return result;
}

inline void Error(const char *msg)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, msg);
    FUN_0000d530();
}
struct Alloc {
    unsigned max_size() const { return 0x3fffffff; }
    T *allocate(unsigned n)
    {
        T *p = (T *)FUN_00000bcc(n * sizeof(T));
        if (p == 0)
            Error(DAT_002d1734);
        return p;
    }
    void construct(T *p, const T &v) { new (p) T(v); }
};
struct ForwardTag {};

struct Cdeque;
extern "C" void FUN_00129090(Cdeque *self);
struct Cdeque {
    unsigned cap_;
    unsigned size_;
    unsigned start_;
    T *data_;
    Cdeque() : cap_(0), size_(0), start_(0), data_(0) {}
    ~Cdeque()
    {
        if (data_) {
            FUN_00129090(this);
            FUN_00000a00(data_);
        }
    }
    unsigned capacity() const { return cap_ == 0 ? 0 : cap_ - 1; }
    unsigned max_size() const
    {
        if (!DAT_003e47d2) {
            DAT_002d1710 = Alloc().max_size();
            --DAT_002d1710;
            DAT_003e47d2 = 1;
        }
        return DAT_002d1710;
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
            Error(DAT_00381168);
        return grow2(cap_ ? cap_ - 1 : 1, n, ms);
    }
    Iter begin()
    {
        Iter r(Value(data_) + start_, data_, data_ + cap_, data_ + start_);
        return r;
    }
    CIter cbegin() { return CIter(Value(data_) + start_, data_, data_ + cap_, data_ + start_); }
    Iter end()
    {
        unsigned i = cap_ ? (start_ + size_) % cap_ : 0;
        return Iter(data_ + i, data_, &data_[cap_], data_ + start_);
    }
    void swap(Cdeque &x)
    {
        if (&x != this) {
            unsigned t;
            T *d;
            t = x.cap_; x.cap_ = cap_; cap_ = t;
            t = x.size_; x.size_ = size_; size_ = t;
            t = x.start_; x.start_ = start_; start_ = t;
            d = x.data_; x.data_ = data_; data_ = d;
        }
    }
};

extern "C" void FUN_0012d098(Cdeque *self, Iter position, unsigned n, const T &x)
{
    Alloc a;
    if (n == 0)
        return;
    if (self->size_ + n <= self->capacity()) {
        Iter b;
        b = self->begin();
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
            unsigned m = min(pb, n);
            for (unsigned i = 0; i < m; ++i) {
                --b;
                a.construct(&*b, *(b + n));
                self->start_ = b.ptr - self->data_;
                ++self->size_;
            }
            Iter i = b + n;
            if (n < pb)
                i = copy(i + n, i + pb, i);
            for (; m > 0; ++i, --m)
                *i = xr;
        } else {
            Iter e = self->end();
            for (unsigned k = pe; k < n; ++k, ++e) {
                a.construct(&*e, xr);
                ++self->size_;
            }
            unsigned m = min(pe, n);
            for (unsigned k = 0; k < m; ++k, ++e) {
                a.construct(&*e, e[-(int)n]);
                ++self->size_;
            }
            Iter i = e;
            i -= n;
            if (n < pe)
                i = copy_backward(i - pe, i - n, i);
            for (; m > 0; --m)
                *--i = xr;
        }
    } else {
        unsigned c = self->grow(self->size_ + n);
        Cdeque tmp;
        tmp.data_ = a.allocate(c + 1);
        tmp.cap_ = c + 1;
        T *p = tmp.data_;
        CIter i = CIter(self->cbegin());
        for (; i < position; ++i, ++p, ++tmp.size_)
            a.construct(p, *i);
        for (; n > 0; --n, ++tmp.size_, ++p)
            a.construct(p, x);
        for (Iter e = self->end(); i < e; ++i, ++p, ++tmp.size_)
            a.construct(p, *i);
        self->swap(tmp);
    }
}
