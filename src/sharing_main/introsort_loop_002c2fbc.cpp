/* HSTMATCH module=hstp_trans_main.prx start=0x002c2fbc end=0x002c31f8 symbol=FUN_002c2fbc lang=c++ */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, the same template as src/eboot/introsort_loop_00279f64.cpp (lane q3, Claude Sonnet 5.6), whose form it takes over; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. MATCH-PENDING matching idiom: the iterator holds its pointer in a base class and declares no copy operator of its own, operator+ and operator- work on a named copy, and the variable that takes the first sample is used again for the split point. */
/* Twin of src/eboot/introsort_loop_002b34fc.cpp. */
/* The main loop of a sort (splits around a middle value, leaves short ranges) for 100-byte records ordered by the int at +0x50. */
struct Record {
    char pad00[0x50];
    int key;            /* 0x50 */
    char pad54[16];
};

struct IterBase {
    Record *p;
};

struct Iter : IterBase {
    Iter() {}
    Iter(Record *q) { p = q; }
    Record &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    Iter &operator+=(int n) { p += n; return *this; }
    Iter &operator-=(int n) { p -= n; return *this; }
    Iter operator+(int n) const { Iter t(*this); t += n; return t; }
    Iter operator-(int n) const { Iter t(*this); t -= n; return t; }
    int operator-(const Iter &other) const { return p - other.p; }
    bool operator==(const Iter &other) const { return p == other.p; }
};

/* The comparator is an empty class derived from an empty base. */
struct LessBase {};
struct KeyLess : LessBase {
    bool operator()(const Record &left, const Record &right) const { return left.key < right.key; }
};

/* "comes before the pivot" */
struct BeforePivot {
    KeyLess comp;
    const Record *pivot;
    BeforePivot(const KeyLess &c, const Record &v) : comp(c), pivot(&v) {}
};

/* "the pivot comes before it", and its negation */
struct PivotBefore {
    KeyLess comp;
    const Record *pivot;
    PivotBefore(const KeyLess &c, const Record &v) : comp(c), pivot(&v) {}
};
struct NotAfterPivot {
    PivotBefore test;
    NotAfterPivot(const PivotBefore &t) : test(t) {}
};

extern int DAT_003ac334;        /* counter that moves the two sample positions */
extern "C" {
void FUN_002c372c(Iter first, Iter second, Record *third);      /* median of three */
Iter FUN_002c3874(Iter first, Iter last, BeforePivot pred);     /* partition */
Iter FUN_002c3d88(Iter first, Iter last, NotAfterPivot pred);   /* partition */
void FUN_002c4040(Iter first, Iter last);                       /* sort of a short range */
Record *FUN_002c3498(const IterBase *position);                 /* the record an iterator stands on */
void FUN_002c31f8(Record *left, Record *right);                 /* swaps two records */
void FUN_002c2fbc(Iter first, Iter last);
}

static inline void SwapItems(IterBase left, Record *rightRecord)
{
    Iter right(rightRecord);
    FUN_002c31f8(FUN_002c3498(&left), FUN_002c3498(&right));
}

static inline void StepCounter()
{
    DAT_003ac334 = DAT_003ac334 + 1;
    if (DAT_003ac334 >= 5)
        DAT_003ac334 = -4;
}

extern "C" void FUN_002c2fbc(Iter first, Iter last)
{
    for (;;) {
        int length = last - first;
        if (length <= 1)
            return;
        if (length < 21) {
            FUN_002c4040(first, last);
            return;
        }
        int quarter = length / 4;
        Iter i = first + (quarter + DAT_003ac334 % 5);
        StepCounter();
        int threeQuarters = (length * 3) / 4;
        Iter j = first + (threeQuarters + DAT_003ac334 % 5);
        StepCounter();
        Iter back = last - 1;
        FUN_002c372c(i, j, back.p);
        i = FUN_002c3874(first, back, BeforePivot(KeyLess(), *back));    /* i is now the split point */
        if (i == first) {
            SwapItems(i, back.p);
            first = FUN_002c3d88(++i, last, NotAfterPivot(PivotBefore(KeyLess(), *first)));
        } else if (i - first < last - i) {
            FUN_002c2fbc(first, i);
            first = i;
        } else {
            FUN_002c2fbc(i, last);
            last = i;
        }
    }
}
