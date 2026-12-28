/* HSTMATCH module=EBOOT.BIN start=0x0027ae64 end=0x0027af84 symbol=FUN_0027ae64 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the exchange takes the found iterator as its plain base class (a slice), which is what keeps it on the stack. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)

struct Record {             /* 48 bytes, exchanged by struct_swap_0027a190.cpp */
    char pad00[0x10];
    int key;                /* 0x10 */
    char pad14[0x1c];
};

struct IterBase {           /* out-of-line operator* lives here */
    Record *p;
};

struct Iter : IterBase {
    Iter(Record *v) { p = v; }
    Iter &operator++() { ++p; return *this; }
    Iter operator-(int n) const { return Iter(p - n); }
};

extern "C" {
Record &FUN_0027a2ec(const IterBase *);         /* operator* */
void FUN_0027a190(Record &, Record &);      /* swap */
}

inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }
inline bool operator<(const Iter &a, const Iter &b) { return a.p < b.p; }

struct KeyLess {
    bool operator()(const Record &a, const Record &b) const { return a.key < b.key; }
};

inline Iter FindMinimum(Iter first, Iter last, KeyLess less)
{
    Iter best = first;
    if (first != last) {
        while (++first != last) {
            if (less(*first.p, *best.p))
                best = first;
        }
    }
    return best;
}

inline void IterSwap(IterBase a, Iter b) { FUN_0027a190(FUN_0027a2ec(&a), FUN_0027a2ec(&b)); }

/* Selection sort. */
extern "C" void FUN_0027ae64(Iter first, Iter last)
{
    if (first != last) {
        Iter limit = last - 1;
        for (; first < limit; ++first) {
            Iter best = FindMinimum(first, last, KeyLess());
            if (best != first)
                IterSwap(best, first);
        }
    }
}
