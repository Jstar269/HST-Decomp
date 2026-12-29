/* HSTMATCH module=hstp_trans_main.prx start=0x0028b248 end=0x0028b474 symbol=FUN_0028b248 lang=c++ */
/* Clone of src/eboot/introsort_loop_00279f64.cpp. Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from earlier drafts of lane p5 (from lane sn8) and lane agy1224p8 (Gemini 4 Neon; its iterator with the pointer in a base class); corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h, the split point goes into the variable of the first sample (one stack word in the game), five levels are inlined and every item goes to the median and to the IterSwap of that header as an iterator; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* The main loop of a sort (splits around a middle value, leaves short ranges) for 48-byte records ordered by the int at +0x10. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_0028b5d0
#define ITEM_SWAP FUN_0028b474
#include "hst/item_iterator.h"

struct Record {
    char pad00[16];
    int key;            /* 0x10 */
    char pad14[28];
};

typedef ItemIterator<Record> Iter;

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
void FUN_0028b93c(Iter first, Iter second, Iter third);      /* median of three */
Iter FUN_0028ba84(Iter first, Iter last, BeforePivot pred);     /* partition */
Iter FUN_0028be90(Iter first, Iter last, NotAfterPivot pred);   /* partition */
void FUN_0028c148(Iter first, Iter last);                       /* sort of a short range */
Record *FUN_0028b5d0(const Iter *position);                 /* the record an iterator stands on */
void FUN_0028b474(Record *left, Record *right);                 /* swaps two records */
void FUN_0028b248(Iter first, Iter last);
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
        FUN_0028b93c(i, j, back);
        i = FUN_0028ba84(first, back, BeforePivot(KeyLess(), *back));    /* i is now the split point */
        if (i == first) {
            IterSwap(i, back);
            ++i;
            first = FUN_0028be90(i, last, NotAfterPivot(PivotBefore(KeyLess(), *first)));
        } else if (i - first < last - i) {
            FUN_0028b248(first, i);
            first = i;
        } else {
            FUN_0028b248(i, last);
            last = i;
        }
    }
}
