/* HSTMATCH module=hstp_trans_main.prx start=0x000b7314 end=0x000b74a8 symbol=FUN_000b7314 lang=c++ */
/* Clone of src/eboot/stable_sort_records_000b4024.cpp (hstclone.py tag r25e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterators, the swap layers and the buffer of hst/draw_sort.h; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* std::stable_sort of the 80-byte draw records: two records are swapped in place, up to 20 go to the insertion sort,
   longer ranges get a temporary buffer and the buffered merge sort. Same shape as stable_sort_by_key_0010cc9c.cpp. */
#define HST_SHARING_MAIN
#include "hst/draw_sort.h"

#pragma inline_depth(5)

/* What the allocation returns: the memory and the number of records that fit into it. */
struct Allocation {
    Rec *data;
    int length;
};

extern "C" {
Allocation FUN_000b77d4(int wanted);         /* get_temporary_buffer: takes fewer records when the memory is short */
void FUN_000009e4(void *);                  /* operator delete[] */
}

/* The temporary buffer with the memory it owns. */
struct OwnedBuffer : TempBuffer {
    explicit OwnedBuffer(int wanted)
    {
        const Allocation &memory = FUN_000b77d4(wanted);
        data = memory.data;
        length = memory.length;
        size = 0;
    }
    ~OwnedBuffer() { FUN_000009e4(data); }
    BufferIt At(Rec *p) { BufferIt it; it.p = p; it.buffer = this; return it; }
    BufferIt begin() { return At(data); }
    BufferIt end() { return At(data + length); }
};

extern "C" void FUN_000b7314(It first, It last, Comp comp)
{
    int n = last - first;
    if (n <= 1)
        return;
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
    OwnedBuffer buffer(n);
    StableSortBuffered(first, last, buffer.begin(), buffer.end(), comp);
}
