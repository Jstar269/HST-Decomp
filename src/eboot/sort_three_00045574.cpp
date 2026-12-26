/* HSTMATCH module=EBOOT.BIN start=0x00045574 end=0x00045690 symbol=FUN_00045574 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Entry {
  unsigned short key;
  unsigned short val;
  Entry &operator=(const Entry &o)
  {
    key = o.key;
    val = o.val;
    return *this;
  }
};

inline void Swap(Entry &a, Entry &b)
{
  Entry t = a;
  a = b;
  b = t;
}


struct Less {
    bool operator()(const Entry &a, const Entry &b) const { return a.key < b.key; }
};
extern "C" void FUN_00045574(Entry *a, Entry *b, Entry *c, Less comp)
{
    bool ac = !comp(*c, *a);
    bool cb = !comp(*b, *c);
    if (ac && cb)
        return;
    if (!ac && !cb) {
        Swap(*a, *b);
        return;
    }
    if (comp(*b, *a))
        Swap(*a, *b);
    if (ac)
        Swap(*b, *c);
    else
        Swap(*a, *c);
}
