/* HSTMATCH module=hstp_trans_main.prx start=0x000b7a00 end=0x000b7cdc symbol=FUN_000b7a00 lang=c++ */
/* Reconstruction by an AI agent: port of stable_sort_buffered_000b4710.cpp from the other module, addresses taken from the disassembly; exact match verified; MATCH-PENDING matching idiom: the cast of the first iterator (only form that copies it through its home slot; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: stable sort of 80-byte records with a temporary buffer: insertion sort up to 20 of them; both
   halves through the buffer when it is large enough, else recursion and a merge in place. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

extern "C" {
Rec *FUN_000b759c(It *);                                /* operator* */
void FUN_000b74a8(Rec *, Rec *);                        /* swap */
void FUN_000b7868(It first, It last, Comp comp);        /* insertion sort */
void FUN_000b91d8(It first, It last, BufferIt out, Comp comp);     /* sorts into the buffer */
It FUN_000b8890(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Comp comp);
void FUN_000b8bf0(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end);
void FUN_000b7a00(It first, It last, BufferIt buffer, BufferIt end, Comp comp);
}

static inline It &operator--(It &it) { --it.p; return it; }
static inline BufferIt &operator+=(BufferIt &it, int n) { it.p += n; return it; }
static inline void Copy(BufferIt &to, const BufferIt &from) { to.p = from.p; to.buffer = from.buffer; }
static inline BufferIt operator+(const BufferIt &it, int n)
{
    BufferIt moved;
    Copy(moved, it);
    moved += n;
    return moved;
}
static inline int DistanceOf(const BufferIt &first, const BufferIt &last, RandomAccessTag) { return last - first; }
static inline int Distance(const BufferIt &first, const BufferIt &last) { return DistanceOf(first, last, RandomAccessTag()); }
static inline bool Less(Comp c, const Rec &a, const Rec &b) { return c(a, b); }
static inline void Swap3(It a, const It &c) { It b; b = c; FUN_000b74a8(FUN_000b759c(&a), FUN_000b759c(&b)); }
static inline void Swap2(It &a, It &b) { Swap3(a, b); }
static inline void IterSwap(It &a, It &b) { Swap2(a, b); }

extern "C" void FUN_000b7a00(It first, It last, BufferIt buffer, BufferIt end, Comp comp)
{
    int n = last - first;
    if (n > 1) {
        if (n == 2) {
            --last;
            if (Less(comp, *last, *first))
                IterSwap(*(It *)&first.p, last);
            return;
        }
        if (n <= 20) {
            FUN_000b7868(first, last, comp);
            return;
        }
        int half = n - n / 2;
        It middle = first;
        Advance(middle, half);
        if (n <= Distance(buffer, end)) {
            FUN_000b91d8(first, middle, buffer, comp);
            FUN_000b91d8(middle, last, buffer + half, comp);
            FUN_000b8890(buffer, buffer + half, buffer + half, buffer + n, first, comp);
        } else {
            FUN_000b7a00(first, middle, buffer, end, comp);
            FUN_000b7a00(middle, last, buffer, end, comp);
            FUN_000b8bf0(first, middle, last, comp, middle - first, last - middle, buffer, end);
        }
    }
}
