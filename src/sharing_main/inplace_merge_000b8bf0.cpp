/* HSTMATCH module=hstp_trans_main.prx start=0x000b8bf0 end=0x000b9050 symbol=FUN_000b8bf0 lang=c++ */
/* Reconstruction by an AI agent: port of inplace_merge_000b5900.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): natural iterators, record order and swap and copy layers of hst/draw_sort.h in place of the slices and address casts; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted neighbouring ranges of 80-byte records in place, with a buffer when it is large enough. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" void InplaceMerge(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end)
{
    if (first == middle || middle == last)
        return;
    if (len1 + len2 == 2) {
        if (comp(*middle, *first))
            IterSwap(first, middle);
        return;
    }
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        MergeBuffered(buffer, CopyToBuffer(first, middle, buffer), middle, last, first, comp);
    } else if (len2 <= size) {
        MergeBackward(first, middle, buffer, CopyToBuffer(middle, last, buffer), last, comp);
    } else {
        It cut1, cut2;
        int len11, len22;
        if (len1 <= len2) {
            len22 = len2 / 2;
            cut2 = middle;
            cut2 += len22;
            cut1 = UpperBound(first, middle, *cut2, comp);
            len11 = Distance(first, cut1);
        } else {
            len11 = len1 / 2;
            cut1 = first;
            cut1 += len11;
            cut2 = LowerBound(middle, last, *cut1, comp);
            len22 = Distance(middle, cut2);
        }
        middle = RotateBuffered(cut1, middle, cut2, len1 - len11, len22, buffer, end);
        InplaceMerge(first, cut1, middle, comp, len11, len22, buffer, end);
        InplaceMerge(middle, cut2, last, comp, len1 - len11, len2 - len22, buffer, end);
    }
}
