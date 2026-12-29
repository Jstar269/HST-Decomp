/* HSTMATCH module=EBOOT.BIN start=0x0027abac end=0x0027ae4c symbol=FUN_0027abac lang=c++ */
/* Clone of src/sharing_main/partition_not_greater_0028be90.cpp (hstclone.py tag r25a): addresses substituted; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h with its IterSwap, five levels are inlined, the loop goes through the same layers, and the result is returned; exact match verified; names and types await human review. */
/* std::partition for a 48-byte record sorted by the int at +0x10 (the bidirectional version of the library): the small
   iterator and predicate functions are inline here and called where the inlining gets too deep. */
#pragma inline_depth(5)     /* as in the game: what the innermost layer of the library's algorithms calls is out of line */
/* The out-of-line instances for this record: operator* of the iterator and the swap of two records. */
#define ITEM_GET FUN_0027a2ec
#define ITEM_SWAP FUN_0027a190
#include "hst/item_iterator.h"

struct Record {
    int unk00[4];
    int key;                  /* 0x10 */
    int unk14[7];
};

typedef ItemIterator<Record> Iter;

struct NotGreater {
    int unk00;
    const Record *pivot;
    bool operator()(const Record &r) const { return !(pivot->key < r.key); }
};

extern "C" {
Record *FUN_0027a2ec(const Iter *it);                    /* *it */
Iter *FUN_0027ab98(Iter *it);                                /* ++it */
Iter *FUN_0027ab70(Iter *it);                                /* --it */
int FUN_0027ab5c(const Iter *a, const Iter *b);              /* !(a < b) */
int FUN_0027ae4c(const NotGreater *pred, const Record *r);     /* pred(r) */
Iter FUN_0027aa3c(const Iter &it);                        /* Iter(it) */
void FUN_0027aa4c(Iter a, Iter b);                         /* iter_swap */
void FUN_0027a190(Record *a, Record *b);                     /* swap */
}

/* Both ends walk towards each other: the innermost layer of UnguardedPartition in hst/item_iterator.h. */
static inline Iter UnguardedPartitionCopies(Iter first, Iter last, const NotGreater &pred)
{
    for (;;) {
        while (FUN_0027ae4c(&pred, FUN_0027a2ec(&first)))
            FUN_0027ab98(&first);
        while (!FUN_0027ae4c(&pred, FUN_0027a2ec(FUN_0027ab70(&last))))
            ;
        if (FUN_0027ab5c(&first, &last))
            break;
        FUN_0027aa4c(first, last);
        FUN_0027ab98(&first);
    }
    return FUN_0027aa3c(first);
}

extern "C" Iter FUN_0027abac(Iter first, Iter last, const NotGreater &pred)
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
