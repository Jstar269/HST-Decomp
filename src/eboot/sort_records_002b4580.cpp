/* HSTMATCH module=EBOOT.BIN start=0x002b4580 end=0x002b46a0 symbol=FUN_002b4580 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, same template as sort_records_0027ae64.cpp; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the exchange takes the found iterator as its plain base class (a slice), which is what keeps it on the stack. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)

struct Record {             /* 100 bytes */
    char pad00[0x50];
    int key;                /* 0x50 */
    char pad54[0x10];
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
Record &FUN_002b39d8(const IterBase *);         /* operator* */
void FUN_002b3738(Record &, Record &);      /* swap */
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

inline void IterSwap(IterBase a, Iter b) { FUN_002b3738(FUN_002b39d8(&a), FUN_002b39d8(&b)); }

/* Selection sort. */
extern "C" void FUN_002b4580(Iter first, Iter last)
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
