/* HSTMATCH module=hstp_trans_main.prx start=0x0010ff44 end=0x00110100 symbol=FUN_0010ff44 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

#pragma inline_depth(8)

extern "C" void *FUN_000111c0(void *dst, const void *src, unsigned n);      /* memmove */

inline It copy_backward(BufferIt first, BufferIt last, It result) {
    while (last != first)
        *--result = *--last;
    return result;
}

inline It copy_backward(It first, It last, It result) {
    int n = last - first;
    KeyedObj **dst = result.base() - n;
    FUN_000111c0(dst, first.base(), n * sizeof(KeyedObj *));
    return It(dst);
}

static inline bool Less(Greater comp, const KeyedObj *const &a, const KeyedObj *const &b) { return comp(a, b); }

extern "C" It FUN_0010ff44(It first1, It last1, BufferIt first2, BufferIt last2, It result, Greater comp) {
    if (first1 == last1)
        return copy_backward(first2, last2, result);
    if (first2 == last2)
        return copy_backward(first1, last1, result);
    --last1;
    --last2;
    while (true) {
        if (Less(comp, *last2, *last1)) {
            *--result = *last1;
            if (first1 == last1)
                return copy_backward(first2, ++last2, result);
            --last1;
        } else {
            *--result = *last2;
            if (first2 == last2)
                return copy_backward(first1, ++last1, result);
            --last2;
        }
    }
}
