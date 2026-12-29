/* HSTMATCH module=EBOOT.BIN start=0x002896f8 end=0x00289b50 symbol=FUN_002896f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the same text as rotate_buffered_000b6a8c.cpp for another item, with the copies of hst/item_iterator.h; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Library algorithm: swaps two neighbouring ranges of 16-byte records, through a buffer when the shorter one fits into it;
   returns the new middle. */
#include "hst/vec.h"
#include "hst/item_iterator.h"

#pragma inline_depth(5)

typedef ItemIterator<Float4> It;

struct TempBuffer {
    int unk00;
    int size;               /* 0x04 records constructed so far */
    Float4 *data;           /* 0x08 */
};

/* What the buffer iterator stands on: reads as the record; writing is the out-of-line operator= below. */
struct BufferSlot {
    Float4 *p;
    TempBuffer *buffer;
    BufferSlot(Float4 *q, TempBuffer *b) : p(q), buffer(b) {}
    operator Float4 &() const { return *p; }
};

struct BufferIt {
    Float4 *p;
    TempBuffer *buffer;
    BufferSlot operator*() const { return BufferSlot(p, buffer); }
    BufferIt &operator++() { ++p; return *this; }
    BufferIt &operator--() { --p; return *this; }
    int operator-(const BufferIt &o) const { return p - o.p; }
    bool operator!=(const BufferIt &o) const { return p != o.p; }
};

extern "C" {
bool FUN_00289b68(const It &, const It &);              /* operator!= */
Float4 *FUN_00289c3c(const It *);                       /* operator* */
It &FUN_00289b94(It &);                                 /* operator++ */
BufferSlot FUN_00289c44(const BufferIt &);              /* operator* */
void FUN_00289ba8(const BufferSlot &, const Float4 &);  /* BufferSlot::operator= */
BufferIt &FUN_00289b80(BufferIt &);                     /* operator++ */
BufferIt FUN_00289b50(const BufferIt &);                /* copy constructor */
void FUN_00289c58(It first, It middle, It last, ForwardTag);    /* rotate without a buffer */
}

/* The innermost layer of the library's copy into the buffer (CopyToBuffer of hst/item_iterator.h). */
inline BufferIt CopyToBufferCopies(It first, It last, BufferIt out)
{
    for (; FUN_00289b68(first, last); FUN_00289b94(first), FUN_00289b80(out))
        FUN_00289ba8(FUN_00289c44(out), *FUN_00289c3c(&first));
    return FUN_00289b50(out);
}

inline void Rotate(const It &first, const It &middle, const It &last) { FUN_00289c58(first, middle, last, RandomAccessTag()); }

extern "C" It FUN_002896f8(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end)
{
    int size = end - buffer;
    if (len1 <= len2 && len1 <= size) {
        BufferIt tail = CopyToBuffer(first, middle, buffer);
        CopyItems(middle, last, first);
        return CopyBackward(buffer, tail, last);
    } else if (len2 <= size) {
        BufferIt tail = CopyToBuffer(middle, last, buffer);
        CopyItemsBackward(first, middle, last);
        return Copy(buffer, tail, first);
    } else {
        Rotate(first, middle, last);
        first += len2;
        return first;
    }
}
