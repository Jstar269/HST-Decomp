/* HSTMATCH module=EBOOT.BIN start=0x000b6ffc end=0x000b74d4 symbol=FUN_000b6ffc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: casts of the first iterator, member-by-member temporary of the buffered record. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges a buffered range of 80-byte records with the range behind the gap, front to back; returns the end of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

static inline Rec *Move(Rec *first, Rec *last, Rec *out)
{
    for (; first < last; ++first, ++out)
        *out = *first;
    return out;
}

static inline Rec *Restore2(const BufferIt &from, const BufferIt &end, Rec *out, RandomAccessTag)
{
    BufferIt first;
    first = from;
    BufferIt last;
    last = end;
    if (from != last) {
        do {
            *out = *first;
            ++first;
            ++out;
        } while (first != last);
    }
    return out;
}
static inline Rec *Restore(const BufferIt &from, const BufferIt &last, Rec *out)
{
    return Restore2(from, last, out, RandomAccessTag());
}

extern "C" It FUN_000b6ffc(BufferIt first1, BufferIt last1, It first2, It last2, It out, Comp comp)
{
    for (; first1 != last1 && first2 != last2; ++out.p) {
        if (comp(*first2, Rec(**(BufferIt *)&first1.p, 0))) {
            *out = *first2;
            ++first2.p;
        } else {
            *out = *first1;
            ++first1;
        }
    }
    if (*(BufferIt *)&first1.p == last1)
        return It(Move(first2.p, last2.p, out.p));
    else
        return It(Restore(*(BufferIt *)&first1.p, last1, out.p));
}
