/* HSTMATCH module=hstp_trans_main.prx start=0x000ba7c4 end=0x000bab60 symbol=FUN_000ba7c4 lang=c++ */
/* Reconstruction by an AI agent (tool not recorded): port of merge_backward_000b74d4.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain iterators, record order and copies of hst/draw_sort.h, without the tag and the record pointer; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges a range of 80-byte records with a buffered range in front of the gap, back to front; returns the start of the output. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" It MergeBackward(It first1, It last1, BufferIt first2, BufferIt last2, It out, Comp comp)
{
    if (first1 == last1)
        return CopyBackward(first2, last2, out);
    if (first2 == last2)
        return CopyItemsBackward(first1, last1, out);
    --last1;
    --last2;
    for (;;) {
        if (comp(*last2, *last1)) {
            *--out = *last1;
            if (first1 == last1) {
                ++last2;
                return CopyBackward(first2, last2, out);
            }
            --last1;
        } else {
            *--out = *last2;
            if (first2 == last2) {
                ++last1;
                return CopyItemsBackward(first1, last1, out);
            }
            --last2;
        }
    }
}
