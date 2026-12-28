/* HSTMATCH module=hstp_trans_main.prx start=0x0029ae94 end=0x0029b2ec symbol=FUN_0029ae94 lang=c++ */
/* Reconstruction by an AI agent: port of rotate_with_scratch_002896f8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. MATCH-PENDING matching idiom: only the second CopyOut takes an empty tag, and it copies the scratch position member by member. */
#include "hst/vec.h"

/* Position in an array of records. */
struct Iter {
    Float4 *at;
    Iter &operator=(const Iter &other) { at = other.at; return *this; }
};

/* The position as this function returns it. */
struct Place {
    Float4 *at;
    Place(Float4 *record) : at(record) {}
    Place(const Iter &position) : at(position.at) {}
};

/* Scratch records: how many are in use and where they start. */
struct Pool {
    int unk00;
    int count;
    Float4 *base;
};

/* Position in the scratch records; writing through it counts them. */
struct Slot {
    Float4 *at;
    Pool *pool;
};

struct CopyTag {};
struct SwapTag : CopyTag {};

extern "C" {
int FUN_0029b304(const Iter *a, const Iter *b);                                     /* a != b */
void FUN_0029b3e0(Slot *out, const Slot *slot);                                     /* copies the position */
const Float4 &FUN_0029b3d8(const Iter *position);                                   /* the record there */
void FUN_0029b344(Slot *slot, const Float4 &record);                                /* writes one record */
Iter *FUN_0029b330(Iter *position);                                                 /* one record on */
Slot *FUN_0029b31c(Slot *slot);                                                     /* one record on */
Slot *FUN_0029b2ec(Slot *out, const Slot *slot);                                    /* copies the position */
void FUN_0029b3f4(Float4 *first, Float4 *middle, Float4 *last, SwapTag);            /* exchanges in place */
}

/* Copies [begin, end) to the scratch records from `scratch` on; *out is the position behind the last one. */
static inline void CopyOut(Slot *out, const Iter &begin, Float4 *end, const Slot &scratch)
{
    Iter first = begin;
    Iter last;
    last.at = end;
    Slot to = scratch;

    while (FUN_0029b304(&first, &last)) {
        Slot here;
        FUN_0029b3e0(&here, &to);
        FUN_0029b344(&here, FUN_0029b3d8(&first));
        FUN_0029b330(&first);
        FUN_0029b31c(&to);
    }
    FUN_0029b2ec(out, &to);
}

static inline void CopyOut(Slot *out, const Iter &begin, Float4 *end, const Slot &scratch, CopyTag)
{
    Iter first = begin;
    Iter last;
    last.at = end;
    Slot to;
    to.pool = scratch.pool;
    to.at = scratch.at;

    while (FUN_0029b304(&first, &last)) {
        Slot here;
        FUN_0029b3e0(&here, &to);
        FUN_0029b344(&here, FUN_0029b3d8(&first));
        FUN_0029b330(&first);
        FUN_0029b31c(&to);
    }
    FUN_0029b2ec(out, &to);
}

static inline Float4 *Copy(const Float4 *first, const Float4 *last, Float4 *to)
{
    for (; first < last; ++first, ++to)
        *to = *first;
    return to;
}

static inline Float4 *CopyBack(const Float4 *first, const Float4 *last, Float4 *to)
{
    while (first < last)
        *--to = *--last;
    return to;
}

/* Copies the scratch records [scratch, last) to `to`; returns the end of the copy. */
static inline Float4 *CopyIn(const Slot &scratch, const Float4 *last, Float4 *to)
{
    Slot from = scratch;

    if (scratch.at != last) {
        do {
            *to = *from.at;
            ++from.at;
            ++to;
        } while (from.at != last);
    }
    return to;
}

/* Position in an array of records that is written from the end down. */
struct Backwards {
    Float4 *at;
    Backwards(Float4 *end) : at(end) {}
    Float4 &operator*() const { Float4 *record = at; return *--record; }
    Backwards operator++(int) { return Backwards(at--); }

    /* Writes the scratch records [scratch, last), the last one first; returns the start of the copy. */
    Float4 *Take(const Slot &scratch, const Float4 *last)
    {
        Slot stop = scratch;

        if (last != scratch.at) {
            do {
                *(*this)++ = *--last;
            } while (last != stop.at);
        }
        return at;
    }
};

/* Exchanges the parts [first, middle) and [middle, last), of `left` and `right` records. The shorter part goes through
   the scratch records if it fits there, otherwise the exchange is made in place. Gives the place where the two parts
   meet now. */
extern "C" Place FUN_0029ae94(Iter first, Iter middle, Iter last, int left, int right, Slot scratch, Slot scratchEnd)
{
    int room = scratchEnd.at - scratch.at;

    if (left <= right && left <= room) {
        Slot out;
        CopyOut(&out, first, middle.at, scratch);
        Float4 *end = out.at;
        Copy(middle.at, last.at, first.at);
        return Place(Backwards(last.at).Take(scratch, end));
    }
    if (right <= room) {
        Slot out;
        CopyOut(&out, middle, last.at, scratch, CopyTag());
        Float4 *end = out.at;
        CopyBack(first.at, middle.at, last.at);
        return Place(CopyIn(scratch, end, first.at));
    }
    SwapTag tag;
    FUN_0029b3f4(first.at, middle.at, last.at, tag);
    first.at += right;
    return first;
}
