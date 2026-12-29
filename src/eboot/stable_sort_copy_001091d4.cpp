/* HSTMATCH module=EBOOT.BIN start=0x001091d4 end=0x001095b8 symbol=FUN_001091d4 lang=c++ */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the draft of lane p3 (Claude Sonnet 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): `first + half` for the middle and a plain ++ of the output; the types of the sort are in one shared header; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

#pragma inline_depth(8)

extern "C" {
void FUN_001076c8(It first, It last, Greater comp);                                       /* insertion sort */
void FUN_00107750(It first, It last, BufferIt buffer, BufferIt buffer_end, Greater comp);       /* sort in place */
BufferIt FUN_00109a20(It first1, It last1, It first2, It last2, BufferIt out, Greater comp);    /* merge */
}

static inline BufferIt CopyTo(It first, It last, BufferIt out)
{
    for (; first != last; ++first, ++out)
        out.Slot() = *first;
    return out;
}
static inline BufferIt CopyReversed(It first, It last, BufferIt out)
{
    for (; first != last; ++out)
        out.Slot() = *--last;
    return out;
}

extern "C" void FUN_001091d4(It first, It last, BufferIt out, Greater comp)
{
    const int count = last - first;
    if (count <= 0)
        return;
    if (count == 1) {
        out.Slot() = *first;
        return;
    }
    if (count == 2) {
        if (comp(*(last - 1), *first))
            CopyReversed(first, last, out);
        else
            CopyTo(first, last, out);
        return;
    }
    if (count <= 20) {
        FUN_001076c8(first, last, comp);
        CopyTo(first, last, out);
        return;
    }
    const int half = count - count / 2;
    const It middle = first + half;
    FUN_00107750(first, middle, out, out + half, comp);
    FUN_00107750(middle, last, out + half, out + count, comp);
    FUN_00109a20(first, first + half, first + half, first + count, out, comp);
}
