/* HSTMATCH module=hstp_trans_main.prx start=0x0028c148 end=0x0028c268 symbol=FUN_0028c148 lang=c++ */
/* Reconstruction by an AI agent: port of sort_records_0027ae64.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h with its IterSwap, five levels are inlined, and the last position is stepped back in place; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_0028b5d0
#define ITEM_SWAP FUN_0028b474
#include "hst/item_iterator.h"

struct Record {             /* 48 bytes, exchanged by struct_swap_0028b474.cpp */
    char pad00[0x10];
    int key;                /* 0x10 */
    char pad14[0x1c];
};

typedef ItemIterator<Record> Iter;

extern "C" {
Record &FUN_0028b5d0(const Iter *);         /* operator* */
void FUN_0028b474(Record &, Record &);      /* swap */
}

struct KeyLess {
    bool operator()(const Record &a, const Record &b) const { return a.key < b.key; }
};

inline Iter FindMinimum(Iter first, Iter last, KeyLess less)
{
    Iter best = first;
    if (first != last) {
        for (++first; first != last; ++first) {
            if (less(*first, *best))
                best = first;
        }
    }
    return best;
}

/* Selection sort. */
extern "C" void FUN_0028c148(Iter first, Iter last)
{
    if (first != last) {
        Iter limit = last;
        --limit;
        for (; first < limit; ++first) {
            Iter best = FindMinimum(first, last, KeyLess());
            if (best != first)
                IterSwap(best, first);
        }
    }
}
