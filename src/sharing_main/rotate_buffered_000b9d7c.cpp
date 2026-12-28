/* HSTMATCH module=hstp_trans_main.prx start=0x000b9d7c end=0x000ba2ec symbol=FUN_000b9d7c lang=c++ */
/* Reconstruction by an AI agent: port of rotate_buffered_000b6a8c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/rotate_buffered_000b6a8c.cpp. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: swaps two neighbouring ranges of 80-byte records, through a buffer when the shorter one fits into it; returns the new middle. */
#include "hst/draw_sort.h"

#pragma inline_depth(8)

extern "C" {
Rec *FUN_000b759c(It *);                                /* operator* */
bool FUN_000b9068(It *, It *);                          /* operator!= */
BufferIt FUN_000b91c4(const BufferIt &);                /* operator* */
void FUN_000b90a8(const BufferIt &, const Rec *);             /* operator= */
void FUN_000b9094(It *);                                /* operator++ */
void FUN_000b9080(BufferIt *);                          /* operator++ */
BufferIt FUN_000b9050(const BufferIt &);                /* copy constructor */
void FUN_000bab80(It first, It middle, It last, RandomAccessTag);     /* rotate */
}

static inline BufferIt Copy3(It first, It last, BufferIt out)
{
    for (; FUN_000b9068(&first, &last); FUN_000b9094(&first), FUN_000b9080(&out)) {
        FUN_000b90a8(FUN_000b91c4(out), FUN_000b759c(&first));
    }
    return FUN_000b9050(out);
}

static inline BufferIt Copy2(const It &first, const It &last, const BufferIt &out) { return Copy3(first, last, out); }
static inline BufferIt Copy(const It &first, const It &last, const BufferIt &out) { return Copy2(first, last, out); }
static inline BufferIt SecondCopy3(It first, It last, const BufferIt &start)
{
    BufferIt out;
    out.buffer = start.buffer;
    out.p = start.p;
    for (; FUN_000b9068(&first, &last); FUN_000b9094(&first), FUN_000b9080(&out)) {
        FUN_000b90a8(FUN_000b91c4(out), FUN_000b759c(&first));
    }
    return FUN_000b9050(out);
}
static inline BufferIt SecondCopy2(const It &first, const It &last, const BufferIt &out) { return SecondCopy3(first, last, out); }
static inline BufferIt SecondCopy(const It &first, const It &last, const BufferIt &out) { return SecondCopy2(first, last, out); }

static inline Rec *Move(Rec *first, Rec *last, Rec *out)
{
    for (; first < last; ++first, ++out)
        *out = *first;
    return out;
}

static inline Rec *MoveBack(Rec *first, Rec *last, Rec *out)
{
    while (first < last)
        *--out = *--last;
    return out;
}

static inline Rec *Restore2(BufferIt first, BufferIt last, Rec *out)
{
    while (first != last) {
        *out = *first;
        ++first;
        ++out;
    }
    return out;
}

static inline Rec *RestoreBack2(BufferIt first, BufferIt last, Rec *out)
{
    while (last != first)
        *--out = *--last;
    return out;
}

static inline Rec *Restore(const BufferIt &first, const BufferIt &last, Rec *out) { return Restore2(first, last, out); }
static inline Rec *RestoreBack(const BufferIt &first, const BufferIt &last, Rec *out) { return RestoreBack2(first, last, out); }

static inline void Rotate2(It first, It middle, const It &last, const RandomAccessTag &tag)
{
    FUN_000bab80(first, middle, last, tag);
}
static inline void Rotate(const It &first, const It &middle, const It &last)
{
    RandomAccessTag tag;
    Rotate2(first, middle, last, tag);
}

extern "C" It FUN_000b9d7c(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end)
{
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        BufferIt tail = Copy(*(It *)&first.p, middle, buffer);
        Move(middle.p, last.p, first.p);
        return It(RestoreBack(buffer, tail, last.p));
    } else if (len2 <= size) {
        BufferIt tail = SecondCopy(*(It *)&middle.p, last, buffer);
        MoveBack(first.p, middle.p, last.p);
        return It(Restore(buffer, tail, first.p));
    } else {
        Rotate(first, middle, last);
        Advance(first, len2);
        return first;
    }
}
