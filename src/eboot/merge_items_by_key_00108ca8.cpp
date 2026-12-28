/* HSTMATCH module=EBOOT.BIN start=0x00108ca8 end=0x00108dc0 symbol=FUN_00108ca8 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/merge_ptr_ranges_00108ca8.cpp, corrected against the disassembly; the shape is the standard library's merge of two ranges; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */

/* An item of the two ranges; they are merged in descending order of key. */
struct Item {
    char pad00[0x20];
    float key;               /* 0x20 */
};

/* Position in a range of item pointers. */
struct ItemIterator {
    Item **ptr;
    int unk04;
    Item *operator*() const { return *ptr; }
    ItemIterator &operator++()
    {
        ++ptr;
        return *this;
    }
};

static inline bool operator==(const ItemIterator &a, const ItemIterator &b) { return a.ptr == b.ptr; }
static inline bool operator!=(const ItemIterator &a, const ItemIterator &b) { return a.ptr != b.ptr; }

/* Position in the output array, as returned. */
struct OutIterator {
    Item **ptr;
    OutIterator() {}
    OutIterator(Item **p) : ptr(p) {}
};

/* Order of the merge: the larger key first. */
struct KeyGreater {
    bool operator()(const Item *a, const Item *b) const { return a->key > b->key; }
};

static inline Item **CopyRange(ItemIterator first, ItemIterator last, Item **result)
{
    for (; first != last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

/* Merges the two sorted ranges into `result`; returns the end of what was written. */
extern "C" OutIterator FUN_00108ca8(ItemIterator first1, ItemIterator last1, ItemIterator first2, ItemIterator last2,
                                    Item **result, KeyGreater greater)
{
    for (; first1 != last1 && first2 != last2; ++result) {
        if (greater(*first2, *first1)) {
            *result = *first2;
            ++first2;
        } else {
            *result = *first1;
            ++first1;
        }
    }
    if (first1 == last1) {
        return OutIterator(CopyRange(first2, last2, result));
    }
    return OutIterator(CopyRange(first1, last1, result));
}
