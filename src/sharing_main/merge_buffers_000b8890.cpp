/* HSTMATCH module=hstp_trans_main.prx start=0x000b8890 end=0x000b8bf0 symbol=FUN_000b8890 lang=c++ */
/* Reconstruction by an AI agent: port of merge_buffers_000b55a0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the unused iterator tag passed by value to Restore2 (tag dispatch as in the library, the same as in merge_backward_000b74d4.cpp). */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted buffered ranges of 80-byte records; returns the end of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

static inline Rec *Restore2(const BufferIt &start, const BufferIt &end, Rec *out, RandomAccessTag)
{
    BufferIt first;
    first = start;
    BufferIt last;
    last = end;
    if (start != end) {
        do {
            *out = *first;
            ++first;
            ++out;
        } while (first != last);
    }
    return out;
}
static inline Rec *Restore(const BufferIt &first, const BufferIt &last, Rec *out)
{
    return Restore2(first, last, out, RandomAccessTag());
}

extern "C" It FUN_000b8890(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Comp comp)
{
    while (first1 != last1 && first2 != last2) {
        if (comp(Rec(*first2, 0), Rec(*first1, 0))) {
            const Rec *value = first2.p;
            *out = *value;
            ++first2;
        } else {
            const Rec *value = first1.p;
            *out = *value;
            ++first1;
        }
        ++out.p;
    }
    if (first1 == last1)
        return It(Restore(first2, last2, out.p));
    return It(Restore(first1, last1, out.p));
}
