/* HSTMATCH module=hstp_trans_main.prx start=0x0010d510 end=0x0010d74c symbol=FUN_0010d510 lang=c++ */
/* Clone of src/eboot/stable_sort_adaptive_00107750.cpp (hstclone.py tag r25e): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the types of the sort are in one shared header; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#include "hst/keyed_sort.h"

extern "C" {
void FUN_0010d488(It first, It last, Greater comp);
void FUN_0010d510(It first, It last, BufferIt buffer, BufferIt buffer_end, Greater comp);
It FUN_0010ea68(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Greater comp);
void FUN_0010eb80(It first, It middle, It last, Greater comp, int count1, int count2, BufferIt buffer, BufferIt buffer_end);
void FUN_0010ef94(It first, It last, BufferIt buffer, Greater comp);
}
extern "C" void FUN_0010d510(It first, It last, BufferIt buffer, BufferIt buffer_end, Greater comp)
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
        FUN_0010d488(first, last, comp);
        return;
    }
    int half = n - n / 2;
    It middle = first + half;
    if (n <= buffer_end - buffer) {
        FUN_0010ef94(first, middle, buffer, comp);
        FUN_0010ef94(middle, last, buffer + half, comp);
        FUN_0010ea68(buffer, buffer + half, buffer + half, buffer + n, first, comp);
    } else {
        FUN_0010d510(first, middle, buffer, buffer_end, comp);
        FUN_0010d510(middle, last, buffer, buffer_end, comp);
        FUN_0010eb80(first, middle, last, comp, middle - first, last - middle, buffer, buffer_end);
    }
}
