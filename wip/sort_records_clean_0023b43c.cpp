/* HSTMATCH module=EBOOT.BIN start=0x0023b43c end=0x0023b5c0 symbol=FUN_0023b43c lang=c++ */
#pragma inline_depth(8)
struct Key { unsigned short s[6]; unsigned int w; };
struct Entry { unsigned char type; char pad[3]; Key key; };
extern "C" {
Entry *FUN_0016bc30(int);
unsigned char FUN_00238cc0(Key *, Key *);
}
struct KeyLess {
    int operator()(const int &x, const int &y) const {
        Entry *a = FUN_0016bc30(x);
        Entry *b = FUN_0016bc30(y);
        int xok = (a->type - 4U) < 2;
        int yok = (b->type - 4U) < 2;
        if (xok && yok)
            return FUN_00238cc0(&a->key, &b->key);
        if (xok && !yok) return 1;
        if (!xok && yok) return 1;
        return 0;
    }
};
struct Iter {
    int *p;
    Iter(int *v) : p(v) {}
    int &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    Iter operator-(int n) const { return Iter(p - n); }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }
inline bool operator<(const Iter &a, const Iter &b) { return a.p < b.p; }
static inline Iter FindMinimum(Iter first, Iter last, KeyLess cmp)
{
    Iter best = first;
    if (first != last) {
        while (++first != last) {
            if (cmp(*first, *best))
                best = first;
        }
    }
    return best;
}
static inline void Swap(Iter a, Iter b)
{
    int value = *a;
    *a = *b;
    *b = value;
}
extern "C" void FUN_0023b43c(Iter first, Iter last)
{
    if (first != last) {
        Iter limit = last - 1;
        for (; first < limit; ++first) {
            Iter best = FindMinimum(first, last, KeyLess());
            if (best != first)
                Swap(best, first);
        }
    }
}
// NEAR 2/97: only stack-frame adjustment differs. A by-value empty dispatch
// tag produces matching bytes but is not corroborated by caller evidence.
// The no-tag function retains a duplicated comparator and inline-depth pragma.
// near miss from lane terraflex-20261205 (unreviewed)
