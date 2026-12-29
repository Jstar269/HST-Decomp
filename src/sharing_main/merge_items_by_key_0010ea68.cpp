/* HSTMATCH module=hstp_trans_main.prx start=0x0010ea68 end=0x0010eb80 symbol=FUN_0010ea68 lang=c++ */
/* Twin of src/eboot/merge_items_by_key_00108ca8.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/merge_ptr_ranges_00108ca8.cpp, corrected against the disassembly; the shape is the standard library's merge of two ranges; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

#pragma inline_depth(8)

static inline KeyedObj **CopyRange(BufferIt first, BufferIt last, KeyedObj **result)
{
    for (; first != last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

/* Merges the two sorted ranges into `result`; returns the end of what was written. */
extern "C" It FUN_0010ea68(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, KeyedObj **result, Greater greater)
{
    for (; first1 != last1 && first2 != last2; ++result) {
        if (greater(*first2, *first1)) {
            *result = *first2;
            ++first2;
        } else {
            *result = *first1;
            ++first1;
        }
    }
    if (first1 == last1) {
        return It(CopyRange(first2, last2, result));
    }
    return It(CopyRange(first1, last1, result));
}
