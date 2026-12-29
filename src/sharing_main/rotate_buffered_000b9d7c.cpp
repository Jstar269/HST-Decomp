/* HSTMATCH module=hstp_trans_main.prx start=0x000b9d7c end=0x000ba2ec symbol=FUN_000b9d7c lang=c++ */
/* Reconstruction by an AI agent: port of rotate_buffered_000b6a8c.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterators, both copies and the rotation of hst/draw_sort.h in place of casts and a second copy helper; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: swaps two neighbouring ranges of 80-byte records, through a buffer when the shorter one fits into it; returns the new middle. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

inline void Rotate(const It &first, const It &middle, const It &last) { RotateRecords(first, middle, last, RandomAccessTag()); }

extern "C" It RotateBuffered(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end)
{
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        BufferIt tail = CopyToBuffer(first, middle, buffer);
        CopyItems(middle, last, first);
        return CopyBackward(buffer, tail, last);
    } else if (len2 <= size) {
        BufferIt tail = CopyToBuffer(middle, last, buffer);
        CopyItemsBackward(first, middle, last);
        return Copy(buffer, tail, first);
    } else {
        Rotate(first, middle, last);
        first += len2;
        return first;
    }
}
