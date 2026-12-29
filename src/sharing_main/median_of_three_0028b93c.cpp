/* HSTMATCH module=hstp_trans_main.prx start=0x0028b93c end=0x0028ba84 symbol=FUN_0028b93c lang=c++ */
/* Reconstruction by an AI agent (lane p5, Claude Sonnet 5.6) from the disassembly, starting from the earlier draft; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h, all three items come in as iterators, the comparator is a local, the swap is the IterSwap of that header, and five levels are inlined; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Twin of src/eboot/median_of_three_0027a658.cpp. */

/* Puts three items in order by key: the median step of the introsort of the C++ library. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_0028b5d0
#define ITEM_SWAP FUN_0028b474
#include "hst/item_iterator.h"

struct Record {
    char pad00[16];
    int key;            /* 0x10 */
};

typedef ItemIterator<Record> Iter;

/* Comparator functor (empty class). */
struct KeyLess {
    bool operator()(const Record &left, const Record &right) const { return left.key < right.key; }
};

extern "C" {
Record *FUN_0028b5d0(const Iter *position);       /* the item an iterator stands on */
void FUN_0028b474(Record *left, Record *right);     /* swaps two items */
}

extern "C" void FUN_0028b93c(Iter first, Iter second, Iter third)
{
    KeyLess comp;
    bool thirdHigh = !comp(*third, *first);
    bool secondHigh = !comp(*second, *third);
    if (thirdHigh && secondHigh)
        return;
    if (!thirdHigh && !secondHigh) {
        IterSwap(first, second);
        return;
    }
    if (comp(*second, *first))
        IterSwap(first, second);
    if (thirdHigh)
        IterSwap(second, third);
    else
        IterSwap(first, third);
}
