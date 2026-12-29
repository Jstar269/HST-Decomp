/* HSTMATCH module=hstp_trans_main.prx start=0x000bab80 end=0x000bac2c symbol=FUN_000bab80 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/rotate_records_000b7890.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator has its position in a base class that the library functions take, instead of a cast of the first one; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator and the swap layers of the library in place of a position split into two classes; exact match verified; names and types await human review. */
/* The library's rotate for forward iterators, on the 80-byte draw records: swaps the first record with the next one from behind the
   middle until both ranges have changed places. */
#define HST_SHARING_MAIN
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
