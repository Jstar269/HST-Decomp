/* HSTMATCH module=EBOOT.BIN start=0x000b6ffc end=0x000b74d4 symbol=FUN_000b6ffc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): plain merge loop with the iterators, the record order and the copies of hst/draw_sort.h, without the casts and the temporary; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges a buffered range of 80-byte records with the range behind the gap, front to back; returns the end of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" It MergeBuffered(BufferIt first1, BufferIt last1, It first2, It last2, It out, Comp comp)
{
    for (; first1 != last1 && first2 != last2; ++out) {
        if (comp(*first2, *first1)) {
            *out = *first2;
            ++first2;
        } else {
            *out = *first1;
            ++first1;
        }
    }
    if (first1 == last1)
        return CopyItems(first2, last2, out);
    return Copy(first1, last1, out);
}
