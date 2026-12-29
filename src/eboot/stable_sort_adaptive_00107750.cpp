/* HSTMATCH module=EBOOT.BIN start=0x00107750 end=0x0010798c symbol=FUN_00107750 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm4); corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

extern "C" {
void FUN_001076c8(It first, It last, Greater comp);
void FUN_00107750(It first, It last, BufferIt buffer, BufferIt buffer_end, Greater comp);
It FUN_00108ca8(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Greater comp);
void FUN_00108dc0(It first, It middle, It last, Greater comp, int count1, int count2, BufferIt buffer, BufferIt buffer_end);
void FUN_001091d4(It first, It last, BufferIt buffer, Greater comp);
}
extern "C" void FUN_00107750(It first, It last, BufferIt buffer, BufferIt buffer_end, Greater comp)
{
    int n = last - first;
    if (n <= 1)
        return;
    if (n == 2) {
        KeyedObj *b = *--last;
        KeyedObj *a = *first;
        if (comp(b, a)) {
            *first = b;
            *last = a;
        }
        return;
    }
    if (n <= 20) {
        FUN_001076c8(first, last, comp);
        return;
    }
    int half = n - n / 2;
    It middle = first + half;
    if (n <= buffer_end - buffer) {
        FUN_001091d4(first, middle, buffer, comp);
        FUN_001091d4(middle, last, buffer + half, comp);
        FUN_00108ca8(buffer, buffer + half, buffer + half, buffer + n, first, comp);
    } else {
        FUN_00107750(first, middle, buffer, buffer_end, comp);
        FUN_00107750(middle, last, buffer, buffer_end, comp);
        FUN_00108dc0(first, middle, last, comp, middle - first, last - middle, buffer, buffer_end);
    }
}
