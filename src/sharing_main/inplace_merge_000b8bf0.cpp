/* HSTMATCH module=hstp_trans_main.prx start=0x000b8bf0 end=0x000b9050 symbol=FUN_000b8bf0 lang=c++ */
/* Reconstruction by an AI agent: port of inplace_merge_000b5900.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/inplace_merge_000b5900.cpp. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: merges two sorted neighbouring ranges of 80-byte records in place, with a buffer when it is large enough. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

extern "C" {
Rec *FUN_000b759c(It *);                                /* operator* */
void FUN_000b74a8(Rec *, Rec *);                        /* swap */
bool FUN_000b9068(It *, It *);                          /* operator!= */
BufferIt FUN_000b91c4(const BufferIt &);                /* operator* */
void FUN_000b90a8(const BufferIt &, const Rec *);             /* operator= */
void FUN_000b9094(It *);                                /* operator++ */
void FUN_000b9080(BufferIt *);                          /* operator++ */
BufferIt FUN_000b9050(const BufferIt &);                /* copy constructor */
It FUN_000b9b84(It first, It last, const Rec &value, Comp comp);
It FUN_000b9c80(It first, It last, const Rec &value, Comp comp);
It FUN_000b9d7c(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end);
It FUN_000ba2ec(BufferIt first1, BufferIt last1, It first2, It last2, It out, Comp comp);
It FUN_000ba7c4(It first1, It last1, BufferIt first2, BufferIt last2, It out, Comp comp);
void FUN_000b8bf0(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end);
}

static inline bool Less(Comp c, const Rec &a, const Rec &b) { return c(a, b); }
static inline void Swap3(It a, const It &c) { It b; b = c; FUN_000b74a8(FUN_000b759c(&a), FUN_000b759c(&b)); }
static inline void Swap2(It &a, It &b) { Swap3(a, b); }
static inline void IterSwap(It &a, It &b) { Swap2(a, b); }

static inline BufferIt Copy3(It first, It last, BufferIt out)
{
    for (; FUN_000b9068(&first, &last); FUN_000b9094(&first), FUN_000b9080(&out)) {
        FUN_000b90a8(FUN_000b91c4(out), FUN_000b759c(&first));
    }
    return FUN_000b9050(out);
}

static inline BufferIt Copy2(const It &first, const It &last, const BufferIt &out) { return Copy3(first, last, out); }
static inline BufferIt Copy(const It &first, const It &last, const BufferIt &out) { return Copy2(first, last, out); }
extern "C" void FUN_000b8bf0(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end)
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
        FUN_000ba2ec(buffer, Copy(*(It *)&first.p, middle, buffer), middle, last, first, comp);
    } else if (len2 <= size) {
        FUN_000ba7c4(first, middle, buffer, Copy(*(It *)&middle.p, last, buffer), last, comp);
    } else {
        It cut1, cut2;
        int len11, len22;
        if (len1 <= len2) {
            len22 = len2 / 2;
            cut2 = middle;
            Advance(cut2, len22);
            cut1 = FUN_000b9b84(first, middle, *cut2, comp);
            len11 = Distance(first, cut1);
        } else {
            len11 = len1 / 2;
            cut1 = first;
            Advance(cut1, len11);
            cut2 = FUN_000b9c80(middle, last, *cut1, comp);
            len22 = Distance(middle, cut2);
        }
        middle = FUN_000b9d7c(cut1, middle, cut2, len1 - len11, len22, buffer, end);
        FUN_000b8bf0(first, cut1, middle, comp, len11, len22, buffer, end);
        FUN_000b8bf0(middle, cut2, last, comp, len1 - len11, len2 - len22, buffer, end);
    }
}
