/* HSTMATCH module=hstp_trans_main.prx start=0x0010fb78 end=0x0010fe18 symbol=FUN_0010fb78 lang=c++ */
/* Reconstruction by an AI agent (tool not recorded): port of rotate_adaptive_00109db8.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

#pragma inline_depth(8)

struct Tag {};

extern "C" {
void *FUN_000111c0(void *, const void *, unsigned int);      /* memmove */
void FUN_00110120(It first, It middle, It last, Tag);        /* rotate */
}

inline BufferIt Copy2(It first, It last, BufferIt result)
{
    for (; first != last; ++first, ++result)
        result.Slot() = *first;
    return result;
}
inline BufferIt Copy(const It &first, const It &last, const BufferIt &result) { return Copy2(first, last, result); }

inline KeyedObj **Move(KeyedObj **first, KeyedObj **last, KeyedObj **result)
{
    int n = last - first;
    FUN_000111c0(result, first, n * sizeof(KeyedObj *));
    return result + n;
}

inline KeyedObj **MoveBack(KeyedObj **first, KeyedObj **last, KeyedObj **result)
{
    int n = last - first;
    FUN_000111c0(result - n, first, n * sizeof(KeyedObj *));
    return result - n;
}

inline It RestoreBack(BufferIt first, BufferIt last, It result)
{
    while (last != first) {
        --last;
        --result;
        *result = *last;
    }
    return result;
}

inline void Restore(BufferIt first, const BufferIt &last, It &result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
}

extern "C" It FUN_0010fb78(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt bufferEnd)
{
    int room = bufferEnd - buffer;
    if (len1 <= len2 && len1 <= room) {
        BufferIt end = Copy(first, middle, buffer);
        Move(middle.base(), last.base(), first.base());
        return RestoreBack(buffer, end, last);
    }
    if (len2 <= room) {
        BufferIt end = Copy(middle, last, buffer);
        MoveBack(first.base(), middle.base(), last.base());
        Restore(buffer, end, first);
        return first;
    }
    Tag tag;
    FUN_00110120(first, middle, last, tag);
    It result = first;
    result.p += len2;
    return result;
}
