/* HSTMATCH module=hstp_trans_main.prx start=0x002c3d88 end=0x002c4028 symbol=FUN_002c3d88 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h with its IterSwap, five levels are inlined, the loop goes through the same layers, and the result is returned; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* std::partition for a 100-byte record sorted by the int at +0x50 (the bidirectional version of the library): the small
   iterator and predicate functions are inline here and called where the inlining gets too deep. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_002c3498
#define ITEM_SWAP FUN_002c31f8
#include "hst/item_iterator.h"

struct Record {
    int unk00[20];
    int key;                  /* 0x50 */
    int unk54[4];
};

typedef ItemIterator<Record> Iter;

struct NotGreater {
    int unk00;
    const Record *pivot;
    bool operator()(const Record &r) const { return !(pivot->key < r.key); }
};

extern "C" {
Record *FUN_002c3498(const Iter *it);                    /* *it */
Iter *FUN_002c3d74(Iter *it);                                /* ++it */
Iter *FUN_002c3d4c(Iter *it);                                /* --it */
int FUN_002c3d38(const Iter *a, const Iter *b);              /* !(a < b) */
int FUN_002c4028(const NotGreater *pred, const Record *r);     /* pred(r) */
Iter FUN_002c3b10(const Iter &it);                        /* Iter(it) */
void FUN_002c3b20(Iter a, Iter b);                         /* iter_swap */
void FUN_002c31f8(Record *a, Record *b);                     /* swap */
}

/* Both ends walk towards each other: the innermost layer of UnguardedPartition in hst/item_iterator.h. */
static inline Iter UnguardedPartitionCopies(Iter first, Iter last, const NotGreater &pred)
{
    for (;;) {
        while (FUN_002c4028(&pred, FUN_002c3498(&first)))
            FUN_002c3d74(&first);
        while (!FUN_002c4028(&pred, FUN_002c3498(FUN_002c3d4c(&last))))
            ;
        if (FUN_002c3d38(&first, &last))
            break;
        FUN_002c3b20(first, last);
        FUN_002c3d74(&first);
    }
    return FUN_002c3b10(first);
}

extern "C" Iter FUN_002c3d88(Iter first, Iter last, const NotGreater &pred)
{
    if (first == last)
        return first;
    bool lowOk = pred(*first);
    --last;
    bool highOk = !pred(*last);
    if (lowOk && highOk)
        return UnguardedPartition(++first, last, pred);
    if (highOk) {
        if (first == last)
            return first;
        do {
            --last;
        } while (first != last && !pred(*last));
        if (first == last)
            return first;
    } else if (lowOk) {
        ++last;
        ++first;
        while (first != last && pred(*first))
            ++first;
        if (first == last)
            return first;
        --last;
    }
    IterSwap(first, last);
    ++first;
    return UnguardedPartition(first, last, pred);
}
