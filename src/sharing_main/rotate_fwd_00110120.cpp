/* HSTMATCH module=hstp_trans_main.prx start=0x00110120 end=0x0011016c symbol=FUN_00110120 lang=c++ */
/* Clone of src/eboot/rotate_fwd_0010a360.cpp (hstclone.py tag lnmc): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the three positions are iterators of one class, and the elements change places with swap(); exact match verified; names and types await human review. */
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
extern "C" void FUN_00110120(Iter first, Iter middle, Iter last)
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
