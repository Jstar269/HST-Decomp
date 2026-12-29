/* HSTMATCH module=EBOOT.BIN start=0x0010a058 end=0x0010a184 symbol=FUN_0010a058 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

#pragma inline_depth(8)

extern "C" void *FUN_000111c0(void *dst, const void *src, unsigned n);      /* memmove */

inline KeyedObj **CopyPointers(KeyedObj **first, KeyedObj **last, KeyedObj **out)
{
    unsigned n = last - first;
    FUN_000111c0(out, first, n * sizeof(KeyedObj *));
    return out + n;
}

inline KeyedObj **Copy(It first, It last, It out)
{
    return CopyPointers(first.base(), last.base(), out.base());
}

inline KeyedObj **Copy(BufferIt first, BufferIt last, It out)
{
    for (; first != last; ++first, ++out)
        *out = *first;
    return out.p;
}

extern "C" It FUN_0010a058(BufferIt first1, BufferIt last1, It first2, It last2, It out, Greater greater)
{
    while (first1 != last1 && first2 != last2) {
        if (greater(*first2, *first1)) {
            *out = *first2;
            ++first2;
        } else {
            *out = *first1;
            ++first1;
        }
        ++out;
    }
    if (first1 == last1)
        return Copy(first2, last2, out);
    return Copy(first1, last1, out);
}
