/* HSTMATCH module=EBOOT.BIN start=0x000b657c end=0x000b6894 symbol=FUN_000b657c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the plain merge loop with the iterators, the record order and the copy of hst/draw_sort.h, without the casts and the second writer; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the reference `rest`; without it the second position is not copied from its place on the stack, and one for the first range does not match either. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted ranges of 80-byte records into the uninitialised buffer; returns the end of the output. */
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" BufferIt MergeToBuffer(It first1, It last1, It first2, It last2, BufferIt out, Comp comp)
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
    if (first1 == last1) {
        const It &rest = first2;
        return CopyToBuffer(rest, last2, out);
    }
    return CopyToBuffer(first1, last1, out);
}
