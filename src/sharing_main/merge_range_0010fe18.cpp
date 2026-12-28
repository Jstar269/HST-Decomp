/* HSTMATCH module=hstp_trans_main.prx start=0x0010fe18 end=0x0010ff44 symbol=FUN_0010fe18 lang=c++ */
/* Reconstruction by an AI agent: port of merge_range_0010a058.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Merges two sorted ranges of items, the one with the higher key first (std::merge). */
#pragma inline_depth(8)
extern "C" void *FUN_000111c0(void *dst, const void *src, unsigned int n);   /* memmove */

struct Item {
    char pad[32];
    float key;                /* 0x20 */
};

struct IterBase {
    Item **p;
};

struct Iter : IterBase {
    Iter(Item **v) { p = v; }
    Item **base() const { return p; }
    Item *&operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

struct BufferIter {           /* an iterator into the temporary buffer */
    Item **p;
    int left;
    Item *operator*() const { return *p; }
    BufferIter &operator++() { ++p; return *this; }
};
inline bool operator==(const BufferIter &a, const BufferIter &b) { return a.p == b.p; }
inline bool operator!=(const BufferIter &a, const BufferIter &b) { return a.p != b.p; }

struct Higher {
    bool operator()(const Item *a, const Item *b) const { return a->key > b->key; }
};

inline Item **CopyPod(Item **first, Item **last, Item ** out)
{
    unsigned n = (last - first) * sizeof(Item *);
    FUN_000111c0(out, first, n);
    return (Item **)((char *)out + n);
}

inline Item **Copy(Iter first, Iter last, Iter out)
{
    return CopyPod(first.base(), last.base(), out.base());
}

inline Item **Copy(BufferIter first, BufferIter last, Iter out)
{
    for (; first != last; ++first, ++out)
        *out = *first;
    return out.p;
}

extern "C" Iter FUN_0010fe18(BufferIter first1, BufferIter last1, Iter first2, Iter last2, Iter out, Higher higher)
{
    while (first1 != last1 && first2 != last2) {
        if (higher(*first2, *first1)) {
            *out = *first2;
            ++first2;
        } else {
            *out = *first1;
            ++first1;
        }
        ++out;
    }
    if (first1 == last1)
        return Copy(first2, last2, out);
    return Copy(first1, last1, out);
}
