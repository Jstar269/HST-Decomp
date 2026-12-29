/* HSTMATCH module=hstp_trans_main.prx start=0x000b8890 end=0x000b8bf0 symbol=FUN_000b8890 lang=c++ */
/* Reconstruction by an AI agent (tool not recorded): port of merge_buffers_000b55a0.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain merge loop with the iterators, the record order and the copies of hst/draw_sort.h, without the tag and the record pointers; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted buffered ranges of 80-byte records; returns the end of the output. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" It MergeBuffers(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Comp comp)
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
        return Copy(first2, last2, out);
    return Copy(first1, last1, out);
}
