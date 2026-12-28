/* HSTMATCH module=EBOOT.BIN start=0x000b5900 end=0x000b5d60 symbol=FUN_000b5900 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the casts of the first iterator (only form that copies it through its home slot). */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted neighbouring ranges of 80-byte records in place, with a buffer when it is large enough. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

extern "C" {
Rec *FUN_000b42ac(It *);                                /* operator* */
void FUN_000b41b8(Rec *, Rec *);                        /* swap */
bool FUN_000b5d78(It *, It *);                          /* operator!= */
BufferIt FUN_000b5ed4(const BufferIt &);                /* operator* */
void FUN_000b5db8(const BufferIt &, const Rec *);             /* operator= */
void FUN_000b5da4(It *);                                /* operator++ */
void FUN_000b5d90(BufferIt *);                          /* operator++ */
BufferIt FUN_000b5d60(const BufferIt &);                /* copy constructor */
It FUN_000b6894(It first, It last, const Rec &value, Comp comp);
It FUN_000b6990(It first, It last, const Rec &value, Comp comp);
It FUN_000b6a8c(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end);
It FUN_000b6ffc(BufferIt first1, BufferIt last1, It first2, It last2, It out, Comp comp);
It FUN_000b74d4(It first1, It last1, BufferIt first2, BufferIt last2, It out, Comp comp);
void FUN_000b5900(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end);
}

static inline bool Less(Comp c, const Rec &a, const Rec &b) { return c(a, b); }
static inline void Swap3(It a, const It &c) { It b; b = c; FUN_000b41b8(FUN_000b42ac(&a), FUN_000b42ac(&b)); }
static inline void Swap2(It &a, It &b) { Swap3(a, b); }
static inline void IterSwap(It &a, It &b) { Swap2(a, b); }

static inline BufferIt Copy3(It first, It last, BufferIt out)
{
    for (; FUN_000b5d78(&first, &last); FUN_000b5da4(&first), FUN_000b5d90(&out)) {
        FUN_000b5db8(FUN_000b5ed4(out), FUN_000b42ac(&first));
    }
    return FUN_000b5d60(out);
}

static inline BufferIt Copy2(const It &first, const It &last, const BufferIt &out) { return Copy3(first, last, out); }
static inline BufferIt Copy(const It &first, const It &last, const BufferIt &out) { return Copy2(first, last, out); }
extern "C" void FUN_000b5900(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end)
{
    if (first == middle || middle == last)
        return;
    if (len1 + len2 == 2) {
        if (Less(comp, *middle, *first))
            IterSwap(*(It *)&first.p, middle);
        return;
    }
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        FUN_000b6ffc(buffer, Copy(*(It *)&first.p, middle, buffer), middle, last, first, comp);
    } else if (len2 <= size) {
        FUN_000b74d4(first, middle, buffer, Copy(*(It *)&middle.p, last, buffer), last, comp);
    } else {
        It cut1, cut2;
        int len11, len22;
        if (len1 <= len2) {
            len22 = len2 / 2;
            cut2 = middle;
            Advance(cut2, len22);
            cut1 = FUN_000b6894(first, middle, *cut2, comp);
            len11 = Distance(first, cut1);
        } else {
            len11 = len1 / 2;
            cut1 = first;
            Advance(cut1, len11);
            cut2 = FUN_000b6990(middle, last, *cut1, comp);
            len22 = Distance(middle, cut2);
        }
        middle = FUN_000b6a8c(cut1, middle, cut2, len1 - len11, len22, buffer, end);
        FUN_000b5900(first, cut1, middle, comp, len11, len22, buffer, end);
        FUN_000b5900(middle, cut2, last, comp, len1 - len11, len2 - len22, buffer, end);
    }
}
