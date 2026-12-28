/* HSTMATCH module=hstp_trans_main.prx start=0x002c372c end=0x002c3874 symbol=FUN_002c372c lang=c++ */
/* Reconstruction by an AI agent (lane p5, Claude Sonnet 5.6) from the disassembly, the same template as src/eboot/median_of_three_0027a658.cpp, for an item with its key at 0x50; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. MATCH-PENDING matching idiom: the iterator declares its own operator= (which keeps the iterator parameters in memory), and the swap takes its second element as a plain pointer. */
/* Twin of src/eboot/median_of_three_002b3c6c.cpp. */

/* Puts three items in order by key: the median step of the introsort of the C++ library, for an item type
   with its key at 0x50. */
struct Item {
    char pad00[0x50];
    int key;            /* 0x50 */
};

/* One-pointer iterator passed by value. */
struct Iter {
    Item *at;
    Iter(Item *item) : at(item) {}
    Iter &operator=(const Iter &other)
    {
        at = other.at;
        return *this;
    }
    Item &operator*() const { return *at; }
};

/* Comparator functor (empty class, passed by value). */
struct KeyLess {
    bool operator()(const Item &left, const Item &right) const { return left.key < right.key; }
};

extern "C" {
Item *FUN_002c3498(const Iter *position);       /* the item an iterator stands on */
void FUN_002c31f8(Item *left, Item *right);     /* swaps two items */
}

static inline void SwapItems(Iter left, Item *rightItem)
{
    Iter right(rightItem);
    FUN_002c31f8(FUN_002c3498(&left), FUN_002c3498(&right));
}

extern "C" void FUN_002c372c(Iter first, Iter second, Item *third, KeyLess comp)
{
    bool thirdHigh = !comp(*third, *first);
    bool secondHigh = !comp(*second, *third);
    if (thirdHigh && secondHigh)
        return;
    if (!thirdHigh && !secondHigh) {
        SwapItems(first, second.at);
        return;
    }
    if (comp(*second, *first))
        SwapItems(first, second.at);
    if (thirdHigh)
        SwapItems(second, third);
    else
        SwapItems(first, third);
}
