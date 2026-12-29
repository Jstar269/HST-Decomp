/* Circular deque: a container that keeps its elements in one ring-shaped block, the wrap-aware iterator over it and the
   copy and swap helpers that its members use. The block has one slot more than the capacity, so that a full deque and an
   empty one differ. The same shape as the cdeque of the compiler's C++ library; names provisional. */
#ifndef HST_CIRCULAR_DEQUE_H
#define HST_CIRCULAR_DEQUE_H

inline void *operator new(unsigned, void *p) { return p; }

template <class T> struct CircularDeque;

/* Position in a circular deque of T. Deque is CircularDeque<T> for the iterator and const CircularDeque<T> for the const
   iterator; the iterator converts to the const iterator. */
template <class T, class Deque> struct CircularIterator {
    T *ptr;
    T *beg;   /* start of the block */
    T *first; /* first element: the order of two positions starts here */
    T *end;   /* end of the block */
    CircularIterator() {}
    CircularIterator(T *position, Deque *deque)
    {
        T *block = deque->data_;
        first = block + deque->start_;
        end = block + deque->cap_;
        beg = block;
        ptr = position;
    }
    template <class D> CircularIterator(const CircularIterator<T, D> &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    CircularIterator(const CircularIterator &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    T &operator*() const { return *ptr; }
    T &operator[](int n) const { return *(*this + n); }
    CircularIterator &operator++()
    {
        if (++ptr == end)
            ptr = beg;
        return *this;
    }
    CircularIterator &operator--()
    {
        if (ptr == beg)
            ptr = end;
        --ptr;
        return *this;
    }
    /* Order of two positions of one deque, from its first element. */
    bool operator<(const CircularIterator<T, const CircularDeque<T> > &y) const
    {
        T *f = first;
        if (ptr >= f) {
            if (y.ptr < f)
                return true;
        } else {
            if (y.ptr >= f)
                return false;
        }
        return ptr < y.ptr;
    }
    CircularIterator &operator+=(int n)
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
    CircularIterator &operator-=(int n) { return *this += -n; }
    CircularIterator operator+(int n) const { return CircularIterator(*this) += n; }
    CircularIterator operator-(int n) const { return CircularIterator(*this) -= n; }
};

/* Number of steps from y to x. */
template <class T, class D1, class D2>
inline int operator-(const CircularIterator<T, D1> &x, const CircularIterator<T, D2> &y)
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

/* Number of steps from first to last: the library's distance() for a random access iterator. */
template <class I> inline int Distance(I first, I last) { return last - first; }

template <class T, class D1, class D2>
inline bool operator!=(const CircularIterator<T, D1> &x, const CircularIterator<T, D2> &y) { return x.ptr != y.ptr; }

template <class U> inline void Swap(U &a, U &b)
{
    U t = a;
    a = b;
    b = t;
}

template <class T> struct CircularDeque {
    typedef CircularIterator<T, CircularDeque> Iterator;
    typedef CircularIterator<T, const CircularDeque> ConstIterator;
    unsigned cap_;   /* 0x00, slots of the block */
    unsigned size_;  /* 0x04, elements in use */
    unsigned start_; /* 0x08, slot of the first element */
    T *data_;        /* 0x0c, the block */
    CircularDeque() : cap_(0), size_(0), start_(0), data_(0) {}
    unsigned size() const { return size_; }
    unsigned capacity() const { return cap_ == 0 ? 0 : cap_ - 1; }
    Iterator begin() { return Iterator(data_ + start_, this); }
    Iterator end() { return Iterator(data_ + (cap_ != 0 ? (start_ + size_) % cap_ : 0), this); }
    void swap(CircularDeque &x)
    {
        if (this != &x) {
            Swap(cap_, x.cap_);
            Swap(size_, x.size_);
            Swap(start_, x.start_);
            Swap(data_, x.data_);
        }
    }
};

template <class U> inline const U &Min(const U &a, const U &b) { return b < a ? b : a; }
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

#endif
