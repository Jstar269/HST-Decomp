/* HSTMATCH module=EBOOT.BIN start=0x0010a058 end=0x0010a184 symbol=FUN_0010a058 lang=c++ */

extern "C" {
void *FUN_000111c0(void *dst, const void *src, unsigned int n);
}

struct Item {
    char pad[32];
    float key;
};

struct Iter {
    Item **ptr;
    int pad;
};
struct PtrIter {
    Item **ptr;
    PtrIter(Item **p) : ptr(p) {}
};
static inline bool operator==(const PtrIter &a, const PtrIter &b) { return a.ptr == b.ptr; }
static inline bool operator!=(const PtrIter &a, const PtrIter &b) { return !(a == b); }
static inline Item **copyTail(PtrIter first, PtrIter last, Item **result)
{
    int count = last.ptr - first.ptr;
    FUN_000111c0(result, first.ptr, count * 4);
    return result + count;
}

static inline int operator==(const Iter &a, const Iter &b) {
    return a.ptr == b.ptr;
}

static inline int operator!=(const Iter &a, const Iter &b) {
    return (a.ptr == b.ptr) ^ 1;
}

extern "C" void FUN_0010a058(Item **&out, Iter first1, Iter last1, PtrIter first2, PtrIter last2, Item **result)
{
    while (first1.ptr != last1.ptr && first2 != last2) {
        if ((*first2.ptr)->key > (*first1.ptr)->key) {
            *result++ = *first2.ptr++;
        } else {
            *result++ = *first1.ptr++;
        }
    }

    if (first1.ptr == last1.ptr) {
        result = copyTail(first2, last2, result);
    } else {
        while (first1.ptr != last1.ptr) {
            *result++ = *first1.ptr++;
        }
    }

    out = result;
}
// Near miss: 64 words differ out of 75 words.
// std::merge implementation merging two sorted ranges of Item* based on float key at +32 using c.ngt.s comparison.
// Iterators first1 and last1 are 8-byte structs copied with lwc1/swc1 into the frame.
// Tail uses memmove when first1 == last1 and a pointer copy loop when first2 == last2.
// near miss from lane dsn5 (unreviewed)
// 2026-12-05: 60/75 words differ. The retail tail calls FUN_000111c0,
// not the unbound memmove symbol; the output is stored through a hidden
// pointer rather than returned in v0. A one-pointer iterator with free
// comparison recovers the xor/sltiu/xori check, but the frame remains
// 48 instead of 64 bytes and iterator/result lifetimes differ. Returning
// the iterator directly and isolating the tail helper did not improve it.
// near miss from lane terraflex-20261205 (unreviewed)
