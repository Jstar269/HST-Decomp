/* HSTMATCH module=EBOOT.BIN start=0x001b9364 end=0x001b9410 symbol=FUN_001b9364 lang=c++ */
/* Clone of src/sharing_main/order_three_by_short_001c7050.cpp (hstclone.py tag s10170158a3r1e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with a compare that takes the elements by const reference and a swap template; exact match verified; names and types await human review. */
struct Item {
  short key;
};

/* Whether the first of two items comes later in the order; called with elements of a pointer array. */
static inline bool Greater(const Item *const &a, const Item *const &b) { return a->key > b->key; }

template <class T> static inline void Swap(T &a, T &b)
{
  T t = a;
  a = b;
  b = t;
}

/* Puts three pointers into descending order of their keys, as a sort does with its first, middle and last element. */
extern "C" void FUN_001b9364(Item **a, Item **b, Item **c)
{
  bool ge13 = !Greater(*c, *a);
  bool ge32 = !Greater(*b, *c);

  if (!ge13 || !ge32) {
    if (!ge13 && !ge32) {
      Swap(*a, *b);
    } else {
      if (Greater(*b, *a))
        Swap(*a, *b);
      if (ge13)
        Swap(*b, *c);
      else
        Swap(*a, *c);
    }
  }
}
