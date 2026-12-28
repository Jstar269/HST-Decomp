/* HSTMATCH module=hstp_trans_main.prx start=0x0024b5d4 end=0x0024b758 symbol=FUN_0024b5d4 lang=c++ */
/* Reconstruction by an AI agent: port of sort_records_0023b43c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the unused by-value tag parameter gives the 16 bytes of frame that retail has and this function does not use. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)
struct Key { unsigned short s[6]; unsigned int w; };
struct Entry { unsigned char type; char pad[3]; Key key; };
extern "C" {
Entry *FUN_00177e58(int);
unsigned char FUN_00248df8(Key *, Key *);
}
struct KeyLess {
    int operator()(const int &x, const int &y) const {
        Entry *a = FUN_00177e58(x);
        Entry *b = FUN_00177e58(y);
        int xok = (a->type - 4U) < 2;
        int yok = (b->type - 4U) < 2;
        if (xok && yok)
            return FUN_00248df8(&a->key, &b->key);
        if (xok && !yok) return 1;
        if (!xok && yok) return 1;
        return 0;
    }
};
struct DispatchTag {};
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
extern "C" void FUN_0024b5d4(Iter first, Iter last, KeyLess comp, DispatchTag)
{
    if (first != last) {
        Iter limit = last - 1;
        for (; first < limit; ++first) {
            Iter best = FindMinimum(first, last, comp);
            if (best != first)
                Swap(best, first);
        }
    }
}
