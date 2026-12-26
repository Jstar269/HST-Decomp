/* HSTMATCH module=hstp_trans_main.prx start=0x0028b93c end=0x0028ba84 symbol=FUN_0028b93c lang=c++ */
/* Hand-written reconstruction (lane p5, Claude Sonnet 5.6) from the disassembly, starting from the earlier draft wip/median_of_three_0027a658.cpp; exact match verified; names and types await human review. Looks like a container or algorithm template of the C++ library; origin not proven. MATCH-PENDING matching idiom: the iterator declares its own operator= (which keeps the iterator parameters in memory), and the swap takes its second element as a plain pointer. */
/* Twin of src/eboot/median_of_three_0027a658.cpp. */

/* Puts three items in order by key: the median step of the introsort of the C++ library. */
struct Item {
    char pad00[16];
    int key;            /* 0x10 */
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
Item *FUN_0028b5d0(const Iter *position);       /* the item an iterator stands on */
void FUN_0028b474(Item *left, Item *right);     /* swaps two items */
}

static inline void SwapItems(Iter left, Item *rightItem)
{
    Iter right(rightItem);
    FUN_0028b474(FUN_0028b5d0(&left), FUN_0028b5d0(&right));
}

extern "C" void FUN_0028b93c(Iter first, Iter second, Item *third, KeyLess comp)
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
