/* The library's stable sort of the 80-byte draw records (0xb4578 to 0xb7bcc): record, order, the iterators of the list and of
   the temporary buffer, and the pieces that several of its functions share. C++ only; names provisional. */
#ifndef HST_DRAW_SORT_H
#define HST_DRAW_SORT_H

#include "hst/vec4_math.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same functions have other addresses there. */
#ifdef HST_SHARING_MAIN
#define SwapRecords FUN_000b74a8
#define GetRecord FUN_000b759c
#define ConstructRecord FUN_000b76d8
#define InsertionSort FUN_000b7868
#define StableSortBuffered FUN_000b7a00
#define MergeBuffers FUN_000b8890
#define InplaceMerge FUN_000b8bf0
#define CopyBufferIt FUN_000b9050
#define NotEqual FUN_000b9068
#define NextSlot FUN_000b9080
#define NextRecord FUN_000b9094
#define AssignSlot FUN_000b90a8
#define GetSlot FUN_000b91c4
#define StableSortToBuffer FUN_000b91d8
#define PreviousRecord FUN_000b95c0
#define AssignRecord FUN_000b95d4
#define MergeToBuffer FUN_000b986c
#define UpperBound FUN_000b9b84
#define LowerBound FUN_000b9c80
#define RotateBuffered FUN_000b9d7c
#define MergeBuffered FUN_000ba2ec
#define MergeBackward FUN_000ba7c4
#define RotateRecords FUN_000bab80
#else
#define SwapRecords FUN_000b41b8
#define GetRecord FUN_000b42ac
#define ConstructRecord FUN_000b43e8
#define InsertionSort FUN_000b4578
#define StableSortBuffered FUN_000b4710
#define MergeBuffers FUN_000b55a0
#define InplaceMerge FUN_000b5900
#define CopyBufferIt FUN_000b5d60
#define NotEqual FUN_000b5d78
#define NextSlot FUN_000b5d90
#define NextRecord FUN_000b5da4
#define AssignSlot FUN_000b5db8
#define GetSlot FUN_000b5ed4
#define StableSortToBuffer FUN_000b5ee8
#define PreviousRecord FUN_000b62d0
#define AssignRecord FUN_000b62e4
#define MergeToBuffer FUN_000b657c
#define UpperBound FUN_000b6894
#define LowerBound FUN_000b6990
#define RotateBuffered FUN_000b6a8c
#define MergeBuffered FUN_000b6ffc
#define MergeBackward FUN_000b74d4
#define RotateRecords FUN_000b7890
#endif

#define ITEM_GET GetRecord
#define ITEM_SWAP SwapRecords
#include "hst/item_iterator.h"

struct Rec {
    Mat4 matrix;            /* 0x00 its last row holds the position */
    int id;                 /* 0x40 */
};

/* Order: ascending by the depth of the position. */
struct Comp {
    bool operator()(Rec a, Rec b) const { return a.matrix.r3.z < b.matrix.r3.z; }
};

typedef ItemIterator<Rec> It;

struct TempBuffer {
    int length;             /* 0x00 records that fit */
    int size;               /* 0x04 records constructed so far */
    Rec *data;              /* 0x08 */
};

extern "C" {
void AssignRecord(Rec *, const Rec *);              /* operator= */
void ConstructRecord(void *, const Rec *);          /* copy constructor */
void *FUN_00002f60(unsigned int, void *);           /* placement new */
}

/* What the buffer iterator stands on: reads as the record; a write assigns to a record that lives and constructs one behind them. */
struct BufferSlot {
    Rec *p;
    TempBuffer *buffer;
    BufferSlot(Rec *q, TempBuffer *b) : p(q), buffer(b) {}
    operator Rec &() const { return *p; }
    void operator=(const Rec &value)
    {
        if (p - buffer->data < buffer->size) {
            AssignRecord(p, &value);
        } else {
            void *memory = FUN_00002f60(sizeof(Rec), p);
            if (memory != 0)
                ConstructRecord(memory, &value);
            buffer->size++;
        }
    }
};

struct BufferIt {
    Rec *p;
    TempBuffer *buffer;
    BufferSlot operator*() const { return BufferSlot(p, buffer); }
    BufferIt &operator++() { ++p; return *this; }
    BufferIt &operator--() { --p; return *this; }
    BufferIt &operator+=(int n) { p += n; return *this; }
    BufferIt operator+(int n) const { BufferIt t(*this); t += n; return t; }
    int operator-(const BufferIt &o) const { return p - o.p; }
    bool operator==(const BufferIt &o) const { return p == o.p; }
    bool operator!=(const BufferIt &o) const { return p != o.p; }
};

extern "C" {
/* Small functions of the library that the innermost layers call. */
Rec *GetRecord(const It *);                         /* operator* */
void SwapRecords(Rec *, Rec *);
bool NotEqual(const It &, const It &);              /* operator!= */
It &NextRecord(It &);                               /* operator++ */
It &PreviousRecord(It &);                           /* operator-- */
BufferSlot GetSlot(const BufferIt &);               /* operator* */
void AssignSlot(const BufferSlot &, const Rec &);   /* BufferSlot::operator= */
BufferIt &NextSlot(BufferIt &);                     /* operator++ */
BufferIt CopyBufferIt(const BufferIt &);            /* copy constructor */

/* The sort and its steps. */
void InsertionSort(It first, It last, Comp comp);
void StableSortBuffered(It first, It last, BufferIt buffer, BufferIt end, Comp comp);
void StableSortToBuffer(It first, It last, BufferIt out, Comp comp);
void InplaceMerge(It first, It middle, It last, Comp comp, int len1, int len2, BufferIt buffer, BufferIt end);
It MergeBuffers(BufferIt first1, BufferIt last1, BufferIt first2, BufferIt last2, It out, Comp comp);
BufferIt MergeToBuffer(It first1, It last1, It first2, It last2, BufferIt out, Comp comp);
It MergeBuffered(BufferIt first1, BufferIt last1, It first2, It last2, It out, Comp comp);
It MergeBackward(It first1, It last1, BufferIt first2, BufferIt last2, It out, Comp comp);
It UpperBound(It first, It last, const Rec &value, Comp comp);
It LowerBound(It first, It last, const Rec &value, Comp comp);
It RotateBuffered(It first, It middle, It last, int len1, int len2, BufferIt buffer, BufferIt end);
void RotateRecords(It first, It middle, It last, ForwardTag);
}

/* The innermost layer of the library's copy into the buffer (CopyToBuffer of hst/item_iterator.h). */
inline BufferIt CopyToBufferCopies(It first, It last, BufferIt out)
{
    for (; NotEqual(first, last); NextRecord(first), NextSlot(out))
        AssignSlot(GetSlot(out), *GetRecord(&first));
    return CopyBufferIt(out);
}

#endif
