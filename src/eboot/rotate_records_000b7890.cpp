/* HSTMATCH module=EBOOT.BIN start=0x000b7890 end=0x000b793c symbol=FUN_000b7890 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator and the swap layers of the library in place of a position split into two classes; exact match verified; names and types await human review. */
/* The library's rotate for forward iterators, on the 80-byte draw records: swaps the first record with the next one from behind the
   middle until both ranges have changed places. */
#include "hst/draw_sort.h"

#pragma inline_depth(5)

extern "C" void RotateRecords(It first, It middle, It last, ForwardTag)
{
    It next = middle;
    while (true) {
        IterSwap(first, next);
        ++first;
        if (first == middle) {
            ++next;
            if (next == last)
                return;
            middle = next;
        } else {
            ++next;
            if (next == last)
                next = middle;
        }
    }
}
