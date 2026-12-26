/* HSTMATCH module=hstp_trans_main.prx start=0x0028b248 end=0x0028b474 symbol=FUN_0028b248 lang=c++ */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the drafts wip/laptop-p5/introsort_loop_near_00279f64.cpp (lane p5, from lane sn8) and wip/introsort_loop_agy_00279f64.cpp (lane agy1224p8, Gemini 4 Neon; its iterator with the pointer in a base class); exact match verified; names and types await human review. Looks like a container or algorithm template of the C++ library; origin not proven. MATCH-PENDING matching idiom: the iterator holds its pointer in a base class and declares no copy operator of its own, operator+ and operator- work on a named copy, and the variable that takes the first sample is used again for the split point. */
/* The main loop of a sort (splits around a middle value, leaves short ranges) for 48-byte records ordered by the int at +0x10. */
struct Record {
    char pad00[16];
    int key;            /* 0x10 */
    char pad14[28];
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

extern int DAT_003a73d0;        /* counter that moves the two sample positions */
extern "C" {
void FUN_0028b93c(Iter first, Iter second, Record *third);      /* median of three */
Iter FUN_0028ba84(Iter first, Iter last, BeforePivot pred);     /* partition */
Iter FUN_0028be90(Iter first, Iter last, NotAfterPivot pred);   /* partition */
void FUN_0028c148(Iter first, Iter last);                       /* sort of a short range */
Record *FUN_0028b5d0(const IterBase *position);                 /* the record an iterator stands on */
void FUN_0028b474(Record *left, Record *right);                 /* swaps two records */
void FUN_0028b248(Iter first, Iter last);
}

static inline void SwapItems(IterBase left, Record *rightRecord)
{
    Iter right(rightRecord);
    FUN_0028b474(FUN_0028b5d0(&left), FUN_0028b5d0(&right));
}

static inline void StepCounter()
{
    DAT_003a73d0 = DAT_003a73d0 + 1;
    if (DAT_003a73d0 >= 5)
        DAT_003a73d0 = -4;
}

extern "C" void FUN_0028b248(Iter first, Iter last)
{
    for (;;) {
        int length = last - first;
        if (length <= 1)
            return;
        if (length < 21) {
            FUN_0028c148(first, last);
            return;
        }
        int quarter = length / 4;
        Iter i = first + (quarter + DAT_003a73d0 % 5);
        StepCounter();
        int threeQuarters = (length * 3) / 4;
        Iter j = first + (threeQuarters + DAT_003a73d0 % 5);
        StepCounter();
        Iter back = last - 1;
        FUN_0028b93c(i, j, back.p);
        i = FUN_0028ba84(first, back, BeforePivot(KeyLess(), *back));    /* i is now the split point */
        if (i == first) {
            SwapItems(i, back.p);
            first = FUN_0028be90(++i, last, NotAfterPivot(PivotBefore(KeyLess(), *first)));
        } else if (i - first < last - i) {
            FUN_0028b248(first, i);
            first = i;
        } else {
            FUN_0028b248(i, last);
            last = i;
        }
    }
}
