/* HSTMATCH module=EBOOT.BIN start=0x0010a360 end=0x0010a3ac symbol=FUN_0010a360 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the three positions are iterators of one class, and the elements change places with swap(); exact match verified; names and types await human review. */
/* Iterator over a vector of ints. */
struct Iter {
    int *p;
    Iter(int *q) : p(q) {}
    int &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }

template <class T> inline void swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

/* The library's rotate for forward iterators: middle becomes the first element. */
extern "C" void FUN_0010a360(Iter first, Iter middle, Iter last)
{
    Iter i = middle;
    for (;;) {
        swap(*first, *i);
        ++first;
        if (first == middle) {
            ++i;
            if (i == last)
                return;
            middle = i;
        } else {
            ++i;
            if (i == last)
                i = middle;
        }
    }
}
