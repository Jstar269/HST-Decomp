/* HSTMATCH module=hstp_trans_main.prx start=0x0029aacc end=0x0029abd0 symbol=FUN_0029aacc lang=c++ */
/* Clone of src/eboot/inplace_merge_00289330.cpp. Reconstruction by an AI agent of std::inplace_merge with _Temporary_buffer for 16-byte elements; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h with its Distance, and the temporary buffer is a class with a constructor and a destructor; exact match verified; names and types await human review. */
#include "hst/item_iterator.h"

struct Elem { int d[4]; };
typedef ItemIterator<Elem> Iter;

/* What the allocation returns: the memory and the number of records that fit into it. */
struct Allocation {
    Elem *data;
    int length;
};

struct TempBuffer;
struct BufferIt {
    Elem *p;
    TempBuffer *buffer;
    BufferIt(Elem *q, TempBuffer *b) : p(q), buffer(b) {}
};

/* The library's temporary buffer: asks for memory for `wanted` records, or for fewer when that fails. */
struct TempBuffer {
    int length;             /* 0x00 records that fit */
    int size;               /* 0x04 records constructed so far */
    Elem *data;             /* 0x08 */
    explicit TempBuffer(const int &wanted);
    ~TempBuffer();
    BufferIt begin() { return BufferIt(data, this); }
    BufferIt end() { return BufferIt(data + length, this); }
};

struct Compare {};

extern "C" {
Allocation FUN_0029ae08(int wanted);
void FUN_000009e4(void *);                  /* operator delete[] */
Iter FUN_0029ae94(Iter first, Iter middle, Iter last, int len1, int len2, BufferIt buffer, BufferIt end);   /* rotate */
}

inline TempBuffer::TempBuffer(const int &wanted)
{
    const Allocation &memory = FUN_0029ae08(wanted);
    length = memory.length;
    size = 0;
    data = memory.data;
}
inline TempBuffer::~TempBuffer() { FUN_000009e4(data); }

template <class T> static inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }

extern "C" void FUN_0029aacc(Iter first, Iter middle, Iter last, Compare comp)
{
    int len1 = Distance(first, middle);
    int len2 = Distance(middle, last);
    TempBuffer buffer(Min(len1, len2));
    FUN_0029ae94(first, middle, last, len1, len2, buffer.begin(), buffer.end());
}
