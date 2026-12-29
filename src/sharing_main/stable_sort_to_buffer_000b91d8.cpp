/* HSTMATCH module=hstp_trans_main.prx start=0x000b91d8 end=0x000b95c0 symbol=FUN_000b91d8 lang=c++ */
/* Reconstruction by an AI agent: port of stable_sort_to_buffer_000b5ee8.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): natural iterators, record order and copy layers of hst/draw_sort.h in place of the slices and address casts; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Stable sort of draw records into the uninitialised buffer: one and two records directly, up to twenty by an
   insertion sort in place, more by two sorted halves in the buffer half of which is merged. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

/* The buffer receives the range from its end to its start. */
inline BufferIt CopyReversedCopies(It first, It last, BufferIt out)
{
    for (; NotEqual(first, last); NextSlot(out))
        AssignSlot(GetSlot(out), *GetRecord(&PreviousRecord(last)));
    return CopyBufferIt(out);
}
inline BufferIt CopyReversedLayer4(const It &first, const It &last, const BufferIt &out) { return CopyReversedCopies(first, last, out); }
inline BufferIt CopyReversedLayer3(const It &first, const It &last, const BufferIt &out) { return CopyReversedLayer4(first, last, out); }
inline BufferIt CopyReversedLayer2(const It &first, const It &last, const BufferIt &out) { return CopyReversedLayer3(first, last, out); }
inline BufferIt CopyReversed(const It &first, const It &last, const BufferIt &out) { return CopyReversedLayer2(first, last, out); }

extern "C" void StableSortToBuffer(It first, It last, BufferIt out, Comp comp)
{
    int count = last - first;
    if (count <= 0)
        return;
    if (count == 1) {
        *out = *first;
        return;
    }
    if (count == 2) {
        if (comp(*(last - 1), *first))
            CopyReversed(first, last, out);
        else
            CopyToBuffer(first, last, out);
        return;
    }
    if (count < 21) {
        InsertionSort(first, last, comp);
        CopyToBuffer(first, last, out);
        return;
    }
    int half = count - count / 2;
    It middle = first + half;
    StableSortBuffered(first, middle, out, out + half, comp);
    StableSortBuffered(middle, last, out + half, out + count, comp);
    MergeToBuffer(first, first + half, first + half, first + count, out, comp);
}
