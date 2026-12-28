/* HSTMATCH module=hstp_trans_main.prx start=0x000ba7c4 end=0x000bab60 symbol=FUN_000ba7c4 lang=c++ */
/* Reconstruction by an AI agent: port of merge_backward_000b74d4.cpp from the other module, addresses taken from the disassembly; exact match verified; MATCH-PENDING matching idiom: the unused iterator tag passed by value to RestoreBack2 (tag dispatch as in the library; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges a range of 80-byte records with a buffered range in front of the gap, back to front; returns the start of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

static inline Rec *MoveBack(Rec *first, Rec *last, Rec *out)
{
    while (first < last)
        *--out = *--last;
    return out;
}

static inline Rec *RestoreBack2(const BufferIt &start, const BufferIt &from, Rec *out, RandomAccessTag)
{
    BufferIt first;
    first = start;
    BufferIt last;
    last = from;
    if (from != start) {
        do {
            --last;
            --out;
            *out = *last;
        } while (last != first);
    }
    return out;
}
static inline Rec *RestoreBack(const BufferIt &first, const BufferIt &last, Rec *out)
{
    return RestoreBack2(first, last, out, RandomAccessTag());
}

extern "C" It FUN_000ba7c4(It first1, It last1, BufferIt first2, BufferIt last2, It out, Comp comp)
{
    if (first1 == last1)
        return It(RestoreBack(first2, last2, out.p));
    if (first2 == last2)
        return It(MoveBack(first1.p, last1.p, out.p));
    --last1.p;
    --last2;
    for (;;) {
        if (comp(Rec(*last2, 0), *last1)) {
            --out.p;
            *out = *last1;
            if (first1 == last1) {
                ++last2;
                return It(RestoreBack(first2, last2, out.p));
            }
            --last1.p;
        } else {
            const Rec *value = last2.p;
            --out.p;
            *out = *value;
            if (first2 == last2) {
                ++last1.p;
                return It(MoveBack(first1.p, last1.p, out.p));
            }
            --last2;
        }
    }
}
