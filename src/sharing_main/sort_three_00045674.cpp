/* HSTMATCH module=hstp_trans_main.prx start=0x00045674 end=0x00045790 symbol=FUN_00045674 lang=c++ */
/* Clone of src/eboot/sort_three_00045574.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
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
extern "C" void FUN_00045674(Entry *a, Entry *b, Entry *c, Less comp)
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
