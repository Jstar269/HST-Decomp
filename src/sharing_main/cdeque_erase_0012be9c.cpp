/* HSTMATCH module=hstp_trans_main.prx start=0x0012be9c end=0x0012c2b8 symbol=FUN_0012be9c lang=c++ */
/* Clone of src/eboot/cdeque_erase_00120cc8.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
/* Adapted from the hand-written range-erase seed in wip/cdeque_erase_0012be9c.cpp. */
#include "hst/block_deque.h"

#pragma inline_depth(8)
typedef void *Element;

template <class P>
struct CircularIterator {
    P *ptr;
    P *beg;
    P *first;
    P *end;
    CircularIterator(P *base, unsigned capacity, unsigned start, unsigned index)
    {
        first = base + start;
        end = base + capacity;
        beg = base;
        ptr = base + index;
    }
    CircularIterator(P *base, unsigned cap, unsigned start, P *position)
        : ptr(position), beg(base), first(beg + start), end(beg + cap) {}
    CircularIterator(const CircularIterator<Element> &o) : ptr(o.ptr), beg(o.beg), first(o.first), end(o.end) {}
    P &operator*() const { return *ptr; }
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
    CircularIterator &operator+=(int n)
    {
        int cap = end - beg;
        int i = n + (ptr - beg);
        if (i < 0)
            i += cap;
        else if (i >= cap)
            i -= cap;
        ptr = beg + i;
        return *this;
    }
    CircularIterator operator+(int n) const
    {
        CircularIterator t(*this);
        t += n;
        return t;
    }
};
typedef CircularIterator<Element> Iterator;
typedef CircularIterator<Element const> ConstIterator;

template <class X, class Y> inline int operator-(const CircularIterator<X> &x, const CircularIterator<Y> &y)
{
    X *f = x.first;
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
template <class X, class Y> inline bool operator==(const CircularIterator<X> &x, const CircularIterator<Y> &y) { return x.ptr == y.ptr; }
template <class X, class Y> inline bool operator!=(const CircularIterator<X> &x, const CircularIterator<Y> &y) { return x.ptr != y.ptr; }

template <class I1, class I2, class O> inline O CopyForward(I1 first, I2 last, O result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}
template <class I1, class I2, class O> inline O CopyBackward(I1 first, I2 last, O result)
{
    while (last != first)
        *--result = *--last;
    return result;
}

static inline Iterator Begin(BlockMap *map)
{
    return Iterator(map->blocks, map->capacity, map->head, map->head);
}

static inline ConstIterator End(BlockMap *map)
{
    unsigned capacity = map->capacity;
    unsigned index = capacity != 0 ? (static_cast<unsigned>(map->head) + map->count) % capacity : 0;
    return ConstIterator(map->blocks, capacity, map->head, &map->blocks[index]);
}

template <class Value>
static inline void Destroy(Value *slot)
{
    slot->~Value();
}

extern "C" Iterator FUN_0012be9c(BlockMap *map, Iterator first, Iterator last)
{
    if (first == last)
        return first;
    Iterator begin = Begin(map);
    ConstIterator end = End(map);
    unsigned offset = first - begin;
    unsigned trailing = end - last;
    unsigned count = last - first;
    if (offset < trailing) {
        CopyBackward(begin, first, last);
        Iterator newBegin = begin + count;
        for (first = begin; first != newBegin; ++first)
            Destroy(&*first);
        map->head = (map->head + count) % static_cast<unsigned>(map->capacity);
    } else {
        CopyForward(last, end, first);
        for (first += trailing; first != end; ++first)
            Destroy(&*first);
    }
    map->count -= count;
    return Begin(map) + offset;
}
