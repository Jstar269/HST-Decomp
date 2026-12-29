/* HSTMATCH module=hstp_trans_main.prx start=0x002c4040 end=0x002c4160 symbol=FUN_002c4040 lang=c++ */
/* Reconstruction by an AI agent: port of sort_records_002b4580.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h with its IterSwap, five levels are inlined, and the last position is stepped back in place; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_002c3498
#define ITEM_SWAP FUN_002c31f8
#include "hst/item_iterator.h"

struct Record {             /* 100 bytes */
    char pad00[0x50];
    int key;                /* 0x50 */
    char pad54[0x10];
};

typedef ItemIterator<Record> Iter;

extern "C" {
Record &FUN_002c3498(const Iter *);         /* operator* */
void FUN_002c31f8(Record &, Record &);      /* swap */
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
extern "C" void FUN_002c4040(Iter first, Iter last)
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
