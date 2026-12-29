/* The iterator that the library's sort functions use on an array of T: one pointer in a class, passed by value. The same shape
   as in the compiler's C++ library; names provisional. */
#ifndef HST_ITEM_ITERATOR_H
#define HST_ITEM_ITERATOR_H

template <class T> struct ItemIterator {
    T *p;
    ItemIterator() {}
    ItemIterator(T *q) : p(q) {}
    T &operator*() const { return *p; }
    ItemIterator &operator++() { return *this += 1; }
    ItemIterator &operator--() { return *this -= 1; }
    ItemIterator &operator+=(int n) { p += n; return *this; }
    ItemIterator &operator-=(int n) { p -= n; return *this; }
    ItemIterator operator+(int n) const { ItemIterator t(*this); t += n; return t; }
    ItemIterator operator-(int n) const { ItemIterator t(*this); t -= n; return t; }
    int operator-(const ItemIterator &other) const { return p - other.p; }
};
template <class T> inline bool operator==(const ItemIterator<T> &a, const ItemIterator<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const ItemIterator<T> &a, const ItemIterator<T> &b) { return !(a == b); }
template <class T> inline bool operator<(const ItemIterator<T> &a, const ItemIterator<T> &b) { return a.p < b.p; }
template <class T> inline bool operator>=(const ItemIterator<T> &a, const ItemIterator<T> &b) { return !(a < b); }

/* The categories of the standard, and the library's distance: the category chooses the version, here always the difference. */
struct InputTag {};
struct ForwardTag : InputTag {};
struct BidirectionalTag : ForwardTag {};
struct RandomAccessTag : BidirectionalTag {};
template <class I> inline int DistanceOf(I first, I last, RandomAccessTag) { return last - first; }
template <class I> inline int Distance(I first, I last) { return DistanceOf(first, last, RandomAccessTag()); }

/* Swaps the items that two iterators stand on. The including source names the out-of-line instances of its item type before
   the include: ITEM_GET is the iterator's operator*, ITEM_SWAP the swap of two items.
   The layers: in the game the innermost loop or swap of an algorithm calls even the smallest functions out of line, so the
   inlining ended there. Four layers that hand the iterators down by reference around one that takes copies, with
   inline_depth(5), give the code of every sort, merge, partition and rotation here; with four or fewer in all the two rotations
   through a buffer don't match. What the layers were in the library isn't known. */
#ifdef ITEM_SWAP
template <class I> inline void IterSwapCopies(I a, I b) { ITEM_SWAP(ITEM_GET(&a), ITEM_GET(&b)); }
template <class I> inline void IterSwapLayer4(const I &a, const I &b) { IterSwapCopies(a, b); }
template <class I> inline void IterSwapLayer3(const I &a, const I &b) { IterSwapLayer4(a, b); }
template <class I> inline void IterSwapLayer2(const I &a, const I &b) { IterSwapLayer3(a, b); }
template <class I> inline void IterSwap(const I &a, const I &b) { IterSwapLayer2(a, b); }
#endif

/* The library's copies, forwards and backwards; each returns the end that it wrote last. Copy and CopyBackward take any
   iterators, CopyItems and CopyItemsBackward two ranges of one array, on the bare pointers. */
template <class In, class Out> inline Out CopyCopies(In first, In last, Out out)
{
    for (; first != last; ++first, ++out)
        *out = *first;
    return out;
}
template <class In, class Out> inline Out CopyBackwardCopies(In first, In last, Out out)
{
    while (last != first)
        *--out = *--last;
    return out;
}
template <class In, class Out> inline Out Copy(const In &first, const In &last, const Out &out) { return CopyCopies(first, last, out); }
template <class In, class Out> inline Out CopyBackward(const In &first, const In &last, const Out &out) { return CopyBackwardCopies(first, last, out); }
template <class T> inline T *CopyPointers(T *first, T *last, T *out)
{
    for (; first < last; ++first, ++out)
        *out = *first;
    return out;
}
template <class T> inline T *CopyPointersBackward(T *first, T *last, T *out)
{
    while (first < last)
        *--out = *--last;
    return out;
}
template <class I> inline I CopyItems(const I &first, const I &last, const I &out) { return I(CopyPointers(first.p, last.p, out.p)); }
template <class I> inline I CopyItemsBackward(const I &first, const I &last, const I &out) { return I(CopyPointersBackward(first.p, last.p, out.p)); }

/* The library's copy into its temporary buffer, and the loop of its partition, go through the same layers. The including source
   has the innermost one, CopyToBufferCopies or UnguardedPartitionCopies, for its item. */
template <class I, class O> inline O CopyToBufferLayer4(const I &first, const I &last, const O &out) { return CopyToBufferCopies(first, last, out); }
template <class I, class O> inline O CopyToBufferLayer3(const I &first, const I &last, const O &out) { return CopyToBufferLayer4(first, last, out); }
template <class I, class O> inline O CopyToBufferLayer2(const I &first, const I &last, const O &out) { return CopyToBufferLayer3(first, last, out); }
template <class I, class O> inline O CopyToBuffer(const I &first, const I &last, const O &out) { return CopyToBufferLayer2(first, last, out); }
template <class I, class P> inline I UnguardedPartitionLayer4(const I &first, const I &last, const P &pred) { return UnguardedPartitionCopies(first, last, pred); }
template <class I, class P> inline I UnguardedPartitionLayer3(const I &first, const I &last, const P &pred) { return UnguardedPartitionLayer4(first, last, pred); }
template <class I, class P> inline I UnguardedPartitionLayer2(const I &first, const I &last, const P &pred) { return UnguardedPartitionLayer3(first, last, pred); }
template <class I, class P> inline I UnguardedPartition(const I &first, const I &last, const P &pred) { return UnguardedPartitionLayer2(first, last, pred); }

#endif
