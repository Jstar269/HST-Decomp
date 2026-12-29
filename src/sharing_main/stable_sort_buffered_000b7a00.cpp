/* HSTMATCH module=hstp_trans_main.prx start=0x000b7a00 end=0x000b7cdc symbol=FUN_000b7a00 lang=c++ */
/* Reconstruction by an AI agent: port of stable_sort_buffered_000b4710.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): natural iterators, record order and swap layers of hst/draw_sort.h in place of the slices and address casts; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: stable sort of 80-byte records with a temporary buffer: insertion sort up to 20 of them; both
   halves through the buffer when it is large enough, else recursion and a merge in place. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" void StableSortBuffered(It first, It last, BufferIt buffer, BufferIt end, Comp comp)
{
    int n = last - first;
    if (n > 1) {
        if (n == 2) {
            --last;
            if (comp(*last, *first))
                IterSwap(first, last);
            return;
        }
        if (n <= 20) {
            InsertionSort(first, last, comp);
            return;
        }
        int half = n - n / 2;
        It middle = first + half;
        if (n <= end - buffer) {
            StableSortToBuffer(first, middle, buffer, comp);
            StableSortToBuffer(middle, last, buffer + half, comp);
            MergeBuffers(buffer, buffer + half, buffer + half, buffer + n, first, comp);
        } else {
            StableSortBuffered(first, middle, buffer, end, comp);
            StableSortBuffered(middle, last, buffer, end, comp);
            InplaceMerge(first, middle, last, comp, middle - first, last - middle, buffer, end);
        }
    }
}
