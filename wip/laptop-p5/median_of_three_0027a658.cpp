/* HSTMATCH module=EBOOT.BIN start=0x0027a658 end=0x0027a7a0 symbol=FUN_0027a658 lang=c++ */
struct Item { char pad00[16]; int key; };
struct Iterator { Item *at; Iterator() {} Iterator(Item *item) : at(item) {}
    Item &operator*() const { return *at; } };
extern "C" {
Item &FUN_0027a2ec(Iterator *position);
void FUN_0027a190(Item &left, Item &right);
}
static inline bool Less(const Item &left, const Item &right) { return left.key < right.key; }
static inline void SwapItems(Iterator left, Iterator right) { FUN_0027a190(FUN_0027a2ec(&left), FUN_0027a2ec(&right)); }
extern "C" void FUN_0027a658(Item *firstItem, Iterator second, Iterator third)
{
    Iterator first(firstItem);
    bool thirdHigh = !Less(*third, *first);
    bool secondHigh = !Less(*second, *third);
    if (thirdHigh && secondHigh)
        return;
    if (!thirdHigh && !secondHigh) {
        SwapItems(first, second);
        return;
    }
    if (Less(*second, *first))
        SwapItems(first, second);
    if (thirdHigh)
        SwapItems(second, third);
    else
        SwapItems(first, third);
}
